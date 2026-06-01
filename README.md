# Smart Glove Embedded System

This project is an AVR ATmega32 smart-glove firmware project that translates hand gestures into readable words on a character LCD. It combines five flex sensors, an MPU6050 accelerometer, ADC sampling, I2C communication, Timer0-based timing, and a CLCD output layer into one embedded application.

Important authorship note: every `.c` module in the project source root is hand written by Mazen Belal. The project does not depend on generated HAL source code for its drivers. The `Debug/` directory contains Eclipse/AVR build outputs and generated makefiles, but the application and driver logic are handwritten C modules.

## What The Project Does

The glove reads two kinds of gesture input:

- Finger bending from five flex sensors connected to ADC channels.
- Hand orientation from the MPU6050 accelerometer over I2C.

The firmware converts the five flex readings into a 5-bit binary code, giving 32 possible combinations. The current tilt direction selects one of several word banks, and the 5-bit flex code indexes a word inside that bank. The selected tilt, word, and binary gesture code are displayed on the CLCD.

## High-Level Architecture

```mermaid
flowchart TD
    UserHand[User hand gesture] --> Flex[5 flex sensors]
    UserHand --> Motion[MPU6050 accelerometer]

    Flex --> ADC[ADC driver]
    Motion --> I2C[I2C/TWI driver]
    I2C --> MPU[MPU6050 driver]

    ADC --> App[Glove_main.c gesture engine]
    MPU --> App
    Timer[Timer0 overflow interrupt] --> App

    App --> WordBank[Tilt-selected word banks]
    WordBank --> CLCD[CLCD driver]
    CLCD --> Display[16x2 character LCD]

    DIO[DIO driver] --> CLCD
    DIO --> MPU
    GI[Global interrupt driver] --> Timer
```

The architecture follows a layered embedded style:

```mermaid
flowchart TB
    APP[Application Layer\nGlove_main.c]
    HAL[HAL / Device Layer\nCLCD, MPU6050]
    MCAL[MCAL Layer\nDIO, ADC, I2C, TIMER0, GI]
    UTIL[Utility Layer\nSTD_TYPES, BIT_MATH]
    HW[Hardware\nATmega32, LCD, MPU6050, Flex Sensors]

    APP --> HAL
    APP --> MCAL
    HAL --> MCAL
    MCAL --> UTIL
    MCAL --> HW
    HAL --> HW
```

## Runtime Flow

```mermaid
flowchart TD
    Start([Power on]) --> Init[I2C, CLCD, MPU6050, Timer0, ADC, GI init]
    Init --> RegisterISR[Register Timer0 overflow callback]
    RegisterISR --> Loop{Main loop}

    Loop --> DevMode{devmode enabled?}
    DevMode -- yes --> ReadRawAccel[Read accelerometer]
    ReadRawAccel --> MapDev[Map X/Y/Z to 0..255]
    MapDev --> ShowDev[Display mapped values]
    ShowDev --> Loop

    DevMode -- no --> TimerFlag{Timer0_Flag set?}
    TimerFlag -- yes --> ReadAccel[Read MPU6050 acceleration]
    ReadAccel --> MapAccel[Map raw acceleration to 0..255]
    MapAccel --> DetectTilt[Detect tilt direction]
    TimerFlag -- no --> FlexRead
    DetectTilt --> FlexRead[Average 5 flex sensor ADC readings]
    FlexRead --> Debounce[Debounce each flex state]
    Debounce --> BinaryCode[Build 5-bit binary code]
    BinaryCode --> SelectBank[Select word bank from tilt]
    SelectBank --> Changed{Code or tilt changed?}
    Changed -- yes --> DisplayWord[Clear LCD and show tilt, word, binary code]
    Changed -- no --> Delay[Delay for stabilization]
    DisplayWord --> Delay
    Delay --> Loop
```

## Gesture Encoding

Each flex sensor is read from one ADC channel:

| Sensor index | ADC channel macro | Bit position |
| --- | --- | --- |
| 0 | `PIN0` | bit 0 |
| 1 | `PIN1` | bit 1 |
| 2 | `PIN2` | bit 2 |
| 3 | `PIN3` | bit 3 |
| 4 | `PIN4` | bit 4 |

The application averages three ADC readings per sensor. Each averaged value is compared against per-finger lower and upper thresholds. If a value is outside the accepted range, the sensor state becomes `1`; otherwise it remains `0`.

```c
lower_threshold = {30, 27, 25, 30, 30}
upper_threshold = {40, 40, 40, 40, 40}
```

The five debounced states are packed into a single 5-bit code:

```text
binary_code = sensor0<<0 | sensor1<<1 | sensor2<<2 | sensor3<<3 | sensor4<<4
```

That gives `0..31`, which is used as the index into the currently selected word list.

## Tilt-Based Word Banks

The MPU6050 accelerometer readings are mapped from approximately `-17000..17000` into `0..255`. The mapped X and Y axes determine the current tilt state:

| Tilt state | Detection rule in `DetectTilt()` | Word bank |
| --- | --- | --- |
| Tilted Left | `Acc_x_mapped < 40` | `words_left` |
| Tilted Right | `Acc_x_mapped > 215` | `words_right` |
| Tilted Backward | `Acc_y_mapped < 15` | `words_backward` |
| Tilted Forward | `Acc_y_mapped > 200` | `words_forward` |
| Upright | X in `130..200` and Y in `50..170` | `words_upright` |
| Moving/unknown | Any non-matching orientation | `words_moving` |

This creates a two-dimensional gesture vocabulary:

- Flex sensors choose a word index.
- Tilt direction chooses the meaning category.

## Hardware Connections From Configuration

| Peripheral | Project setting |
| --- | --- |
| MCU target | `atmega32` from `Debug/makefile` |
| CPU frequency | `F_CPU 8000000UL` |
| I2C clock | `100 kHz` |
| MPU6050 I2C address | `0xD0` write address, AD0 low |
| MPU6050 accelerometer range | `+/-2g` |
| MPU6050 gyro range | `+/-2000 deg/s` |
| Flex sensor ADC channels | ADC channels `0..4` |
| CLCD data port | `PORT_u8D` |
| CLCD control port | `PORT_u8B` |
| CLCD control pins | `RS=PIN0`, `RW=PIN1`, `EN=PIN2` |
| Timer0 mode | Overflow mode |
| Timer0 prescaler | No division |
| Timer0 preload | `128` in `Glove_main.c` |

## Source Module Architecture

The project uses the common embedded split of:

- `*_interface.h`: public API for the module.
- `*_config.h`: compile-time configuration.
- `*_private.h`: register maps, private constants, and implementation-only details.
- `*_program.c`: handwritten module implementation.

## Handwritten C Modules

### `Glove_main.c`

This is the application layer and gesture engine. It owns the complete runtime sequence:

- Initializes I2C, CLCD, MPU6050, Timer0, ADC, and global interrupts.
- Registers `Timer0_ISR()` as the Timer0 overflow callback.
- Reads and maps MPU6050 accelerometer values.
- Detects tilt direction with `DetectTilt()`.
- Reads five flex sensor channels using `getAveragedReading()`.
- Debounces flex states using `updateDebouncedStates()`.
- Packs flex states into a 5-bit gesture code using `calculateBinaryCode()`.
- Selects the correct word bank based on the current tilt.
- Updates the LCD only when the binary code or tilt state changes.
- Provides a `devmode` path for displaying mapped accelerometer values directly.

The application is deliberately simple and loop-driven, with Timer0 used to raise a periodic flag instead of doing heavy work inside the interrupt.

### `DIO_program.c`

This is the digital I/O MCAL driver. It directly controls ATmega32 port registers through handwritten register macros in `DIO_private.h`.

Main responsibilities:

- Set complete port direction with `DIO_voidSetPortDir()`.
- Write complete port values with `DIO_voidSetPortVal()`.
- Set individual pin direction with `DIO_voidSetPinDir()`.
- Write individual pin values with `DIO_voidSetPinVal()`.
- Read input pin state with `DIO_u8GetPinVal()`.

This module is used by the CLCD driver for data/control pins and by the MPU6050 driver to configure the I2C pins with pull-ups.

### `ADC_program.c`

This is the ADC MCAL driver for reading analog flex sensor voltages.

Main responsibilities:

- Configures ADC reference to AVCC.
- Selects 10-bit conversion mode.
- Sets ADC prescaler to division by 128.
- Enables the ADC peripheral.
- Provides blocking channel reads through `ADC_u16GetChannelReading()`.
- Provides synchronous timeout-aware reads through `ADC_eGetChannelReadingSynch()`.
- Includes an asynchronous API shape with callback storage for interrupt-driven conversion.

In the main application, the blocking read API is used to sample channels `0..4` for the flex sensors.

### `I2C_program.c`

This is the I2C/TWI MCAL driver used to communicate with the MPU6050.

Main responsibilities:

- Calculates and sets the TWI bit rate using `F_CPU`, `I2C_CLOCK_SPEED`, and `I2C_PRESCALER`.
- Generates start and repeated-start conditions.
- Sends SLA+W and SLA+R addresses.
- Writes bytes to the bus.
- Reads bytes with ACK or NACK.
- Generates stop conditions.
- Checks hardware TWI status codes after bus operations.

This module is intentionally low-level: it exposes bus primitives, while the MPU6050 module builds sensor-specific transactions on top.

### `MPU6050_program.c`

This is the device driver for the MPU6050 motion sensor.

Main responsibilities:

- Configures the I2C pins on `PORTC` and enables pull-ups.
- Waits for sensor power-up.
- Writes sensor configuration registers:
  - sample rate divider
  - power management clock source
  - accelerometer full-scale range
  - gyroscope full-scale range
  - data-ready interrupt enable
- Reads six consecutive accelerometer bytes starting at `ACCEL_XOUT_H`.
- Combines high and low bytes into signed integer axis readings.
- Maps raw axis values into a convenient `0..255` range.

The application uses only the accelerometer part of the MPU6050 for orientation classification.

### `CLCD_program.c`

This is the character LCD HAL driver.

Main responsibilities:

- Sends LCD commands through a private `CLCD_voidSendCommand()` helper.
- Sends display data through a private `CLCD_voidSendDaTa()` helper.
- Initializes the LCD with function-set, display-control, and clear-display commands.
- Prints strings with `CLCD_voidSendString()`.
- Prints unsigned numbers with `CLCD_voidSendNum()`.
- Moves the cursor using `CLCD_voidSetPosition()`.
- Stores and prints custom CGRAM patterns using `CLCD_voidSendSpecialPattern()`.
- Clears the display using `CLCD_voidClearDisplay()`.

The CLCD is the final user-facing output stage for tilt, selected word, and binary gesture code.

### `TIMER0_program.c`

This is the Timer0 MCAL driver.

Main responsibilities:

- Configures Timer0 mode at compile time using `TIMER0_config.h`.
- Enables either overflow or compare-match interrupt source.
- Selects the configured prescaler.
- Sets preload and compare-match values.
- Registers callback functions for overflow and compare-match events.
- Dispatches AVR interrupt vectors to the registered callbacks.

In this project, Timer0 runs in overflow mode. The application registers `Timer0_ISR()`, which sets `Timer0_Flag`. The main loop then performs the actual accelerometer read and tilt detection outside the interrupt context.

### `GI_program.c`

This is the global interrupt driver.

Main responsibilities:

- Enables global interrupts by setting the `GIE` bit in `SREG`.
- Provides a disable function for global interrupt control.

The main application calls `GI_voidEnable()` after peripheral initialization so Timer0 interrupts can trigger the callback flow.

## Utility Headers

### `STD_TYPES.h`

Defines fixed-width style aliases used across the whole firmware:

- `u8`, `s8`
- `u16`, `s16`
- `u32`, `s32`
- `u64`, `s64`
- `f32`, `f64`, `f128`

It also defines `NULL` and the shared `Std_Err_e` enum with `OK`, `NOT_OK`, and `TIME_OUT_ERR`.

### `BIT_MATH.h`

Provides the bit-manipulation macros used by the low-level drivers:

- `SET_BIT`
- `CLR_BIT`
- `TOG_BIT`
- `GET_BIT`

These macros make register-level code shorter and more readable.

## Data Path Summary

```mermaid
sequenceDiagram
    participant Main as Glove_main.c
    participant Timer as TIMER0
    participant ADC as ADC driver
    participant MPU as MPU6050 driver
    participant I2C as I2C driver
    participant LCD as CLCD driver

    Timer->>Main: Overflow callback sets Timer0_Flag
    Main->>MPU: Read accelerometer
    MPU->>I2C: Start, write register, repeated start, read bytes
    I2C-->>MPU: Raw accel bytes
    MPU-->>Main: Acc_x, Acc_y, Acc_z
    Main->>Main: Map axes and detect tilt
    Main->>ADC: Read channels 0..4
    ADC-->>Main: Flex sensor values
    Main->>Main: Average, threshold, debounce, build 5-bit code
    Main->>Main: Select word bank from tilt
    Main->>LCD: Print tilt, word, and binary code
```

## Build Notes

The `Debug/makefile` shows the project is configured for:

```text
MCU: atmega32
Compiler/linker: avr-gcc
Output ELF: Debug/Glove.elf
Output HEX: Debug/Glove.hex
Map file: Debug/Glove.map
Listing: Debug/Glove.lss
```

Typical Eclipse AVR flow:

1. Import/open the project in Eclipse.
2. Build the project.
3. Flash `Debug/Glove.hex` to the ATmega32.

Command-line builds may also be possible from the `Debug/` directory if the AVR toolchain is installed and available in `PATH`:

```sh
make all
```

## Project Tree

```text
.
|-- Glove_main.c
|-- STD_TYPES.h
|-- BIT_MATH.h
|-- DIO_program.c / DIO_interface.h / DIO_private.h / DIO_config.h
|-- ADC_program.c / ADC_interface.h / ADC_private.h / ADC_config.h
|-- I2C_program.c / I2C_interface.h / I2C_private.h / I2C_config.h
|-- MPU6050_program.c / MPU6050_interface.h / MPU6050_private.h / MPU6050_config.h
|-- CLCD_program.c / CLCD_interface.h / CLCD_private.h / CLCD_config.h
|-- TIMER0_program.c / TIMER0_interface.h / TIMER0_private.h / TIMER0_config.h
|-- GI_program.c / GI_interface.h / GI_private.h
|-- Debug/
|   |-- Glove.elf
|   |-- Glove.hex
|   |-- Glove.map
|   |-- generated makefiles and object files
|-- Glove_backup.txt
`-- Glove.rar
```

## Design Highlights

- Fully handwritten embedded C source modules.
- Clear MCAL/HAL/application separation.
- Direct ATmega32 register access for learning-level transparency.
- MPU6050 abstraction built on top of a reusable I2C driver.
- CLCD abstraction built on top of a reusable DIO driver.
- Gesture vocabulary scales naturally to 32 entries per tilt direction.
- LCD refresh is optimized by updating only when the displayed gesture changes.
- Timer interrupt work is kept light by using a flag and handling sensor logic in the main loop.

## Future Improvements

Possible next steps for the firmware:

- Calibrate flex thresholds at startup and store calibrated ranges.
- Replace string comparisons for tilt state with an enum.
- Add a formal gesture configuration table instead of separate word arrays.
- Complete and test the asynchronous ADC path.
- Add null checks before calling Timer0 callback pointers inside interrupt vectors.
- Add a hardware wiring diagram with exact ATmega32 pin numbers.
- Add UART logging for debugging without using the LCD.

