#include <util/delay.h>
#include "MPU6050_interface.h"
#include "I2C_interface.h"
#include "CLCD_interface.h"
#include "DIO_interface.h"
#include "GI_interface.h"
#include "TIMER0_interface.h"
#include "ADC_interface.h"
#include <string.h>
#include <stdbool.h>

// Tilt Detection Variables
char currentTilt[16] = "Starting";
char last_displayed_tilt[16] = "Starting";
int stableCounter = 0;
const int stableThreshold = 10;
volatile u8 Timer0_Flag = 0;
int Acc_x, Acc_y, Acc_z;
u8 Acc_x_mapped, Acc_y_mapped, Acc_z_mapped;

// Flex Sensor Variables
#define NUM_SENSORS 5
#define AVG_SAMPLES 3
#define DEBOUNCE_THRESHOLD 2
u16 sensor_values[NUM_SENSORS];
u8 sensor_channels[NUM_SENSORS] = {PIN0, PIN1, PIN2, PIN3, PIN4};
u8 binary_states[NUM_SENSORS] = {0};
u8 binary_code = 0;
u8 last_binary_code = 0xFF;

const u8 lower_threshold[NUM_SENSORS] = {30, 27, 25, 30, 30};
const u8 upper_threshold[NUM_SENSORS] = {40, 40, 40, 40, 40};

// Word Lists
char *words_left[32] = {
    "Pending...", "Important", "Urgent", "Critical", "Stop", "Go", "Wait", "Come",
    "Help", "Walk", "Run", "Turn", "Sit", "Stand", "Jump", "Wave",
    "Pick", "Drop", "Carry", "Lift", "Push", "Pull", "Throw", "Catch",
    "Climb", "Swing", "Slide", "Spin", "Kick", "Move", "Reach", "Point"
};


char *words_right[32] = {
    "Pending...", "Agree", "Disagree", "Approve", "Deny", "Yes", "No", "Please",
    "Thank", "Friend", "Family", "Happy", "Sad", "Work", "School", "Play",
    "Read", "Write", "Listen", "Watch", "Love", "Hate", "Think", "Dream",
    "Feel", "Right", "Soft", "Hard", "Bright", "Dark", "Quick", "Steady"
};

char *words_forward[32] = {
    "Pending...", "Start", "Stop", "Forward", "Backward", "First", "Second", "Third",
    "Car", "Bike", "Train", "Plane", "Home", "Office", "Market", "Park",
    "Street", "Room", "Garden", "Shop", "Beach", "Mountain", "River", "Ocean",
    "Sky", "Cloud", "Rain", "Sun", "Moon", "Star", "Time", "Life"
};

char *words_backward[32] = {
    "Pending...", "Yesterday", "Today", "Tomorrow", "Past", "Present", "Future", "Old",
    "New", "Day", "Night", "Week", "Month", "Year", "Birthday", "Holiday",
    "Vacation", "Winter", "Spring", "Summer", "Autumn", "Morning", "Noon", "Evening",
    "Midnight", "Sunrise", "Sunset", "Journey", "Adventure", "Explore", "Discover", "Enjoy"
};

char *words_upright[32] = {
    "Pending...", "Hello", "Hi", "Hey", "Good Morning", "Good Afternoon", "Good Evening", "Goodbye",
    "See You", "Take Care", "Welcome", "Thanks", "Sorry", "Please", "Excuse Me", "No Problem",
    "Love", "Hate", "Happy", "Sad", "Excited", "Angry", "Calm", "Tired",
    "Confused", "Scared", "Proud", "Lonely", "Hopeful", "Grateful", "Cheerful", "Worried"
};

char *words_moving[32] = {
		"!!!!!","!!!!!","!!!!!","!!!!!","!!!!!","!!!!!","!!!!!","!!!!!",
		"!!!!!","!!!!!","!!!!!","!!!!!","!!!!!","!!!!!","!!!!!","!!!!!",
		"!!!!!","!!!!!","!!!!!","!!!!!","!!!!!","!!!!!","!!!!!","!!!!!",
		"!!!!!","!!!!!","!!!!!","!!!!!","!!!!!","!!!!!","!!!!!","!!!!!",
};


// Function Prototypes
void DetectTilt(void);
void Timer0_ISR(void);
u16 getAveragedReading(u8 channel);
u8 getBinaryState(u16 sensor_value, u8 sensor_index);
void updateDebouncedStates(u8 *binary_states);
u8 calculateBinaryCode(u8 *binary_states);
void displayBinaryCode(u8 binary_combination);
void displayWordAndTilt(const char *tilt, char **word_list, u8 binary_combination);
void DisplayMappedValues(int Acc_x, int Acc_y, int Acc_z);

bool devmode = false;

int main(void)
{
	// Initialization
	I2C_voidInit();
	CLCD_voidInit();
	MPU6050_voidInit();
	TIMER0_voidInit();
	ADC_voidInit();
	GI_voidEnable();

	// Register Timer ISR
	TIMER0_e_SetCallBackOVF(Timer0_ISR);
	TIMER0_voidSetPreLoad(128);

	// Main Loop
	while (1)
	{
		if (devmode)
		{
			// In development mode, display raw accelerometer values
			MPU6050_voidReadAccel(&Acc_x, &Acc_y, &Acc_z);
			Acc_x_mapped = MPU6050_u8MapValue(Acc_x, -17000, 17000, 0, 255);
			Acc_y_mapped = MPU6050_u8MapValue(Acc_y, -17000, 17000, 0, 255);
			Acc_z_mapped = MPU6050_u8MapValue(Acc_z, -17000, 17000, 0, 255);
			DisplayMappedValues(Acc_x_mapped, Acc_y_mapped, Acc_z_mapped);
			_delay_ms(500);
		}
		else
		{

			// Step 1: Detect Tilt Direction (using timer flag for debounce)
			if (Timer0_Flag)
			{
				Timer0_Flag = 0; // Reset timer flag
				MPU6050_voidReadAccel(&Acc_x, &Acc_y, &Acc_z);
				Acc_x_mapped = MPU6050_u8MapValue(Acc_x, -17000, 17000, 0, 255);
				Acc_y_mapped = MPU6050_u8MapValue(Acc_y, -17000, 17000, 0, 255);
				Acc_z_mapped = MPU6050_u8MapValue(Acc_z, -17000, 17000, 0, 255);
				DetectTilt();
			}

			// Step 2: Read and Process Flex Sensor Data
			for (u8 i = 0; i < NUM_SENSORS; i++)
			{
				sensor_values[i] = getAveragedReading(sensor_channels[i]);
			}
			updateDebouncedStates(binary_states);
			binary_code = calculateBinaryCode(binary_states);

			// Step 3: Select the Appropriate Word List Based on Tilt
			char **currentWordList;
			if (strcmp(currentTilt, "Tilted Left") == 0)
				currentWordList = words_left;
			else if (strcmp(currentTilt, "Tilted Right") == 0)
				currentWordList = words_right;
			else if (strcmp(currentTilt, "Tilted Forward") == 0)
				currentWordList = words_forward;
			else if (strcmp(currentTilt, "Tilted Backward") == 0)
				currentWordList = words_backward;
			else if (strcmp(currentTilt, "Upright") == 0)
				currentWordList = words_upright;
			else
				currentWordList = words_moving;

			// Step 4: Display Word and Binary Code if Updated
			if (binary_code != last_binary_code || strcmp(currentTilt, last_displayed_tilt) != 0)
			{
				displayWordAndTilt(currentTilt, currentWordList, binary_code);
				last_binary_code = binary_code;
				strcpy(last_displayed_tilt, currentTilt);
			}
			_delay_ms(200); // delay for user stablization
		}
	}
	return 0;
}

// Tilt Detection Function
void DetectTilt(void)
{
	if (Acc_x_mapped < 40) //less than 40
		strcpy(currentTilt, "Tilted Left");
	else if (Acc_x_mapped > 215)// greater than 225
		strcpy(currentTilt, "Tilted Right");
	else if (Acc_y_mapped < 15)//less than 15
		strcpy(currentTilt, "Tilted Backward");
	else if (Acc_y_mapped > 200)// greater than 200
		strcpy(currentTilt, "Tilted Forward");
	else if (Acc_x_mapped >130 && Acc_x_mapped<200 && Acc_y_mapped > 50 && Acc_y_mapped<170)
		strcpy(currentTilt, "Upright");

	if (strcmp(currentTilt, last_displayed_tilt) == 0)
		stableCounter++;
	else
		stableCounter = 0;

	if (stableCounter >= stableThreshold)
	{
		stableCounter = 0; // Reset stable counter
	}
}

// Timer Overflow ISR
void Timer0_ISR(void)
{
	Timer0_Flag = 1;
}

// Get Averaged ADC Reading
u16 getAveragedReading(u8 channel)
{
	u32 sum = 0;
	for (u8 i = 0; i < AVG_SAMPLES; i++)
	{
		sum += ADC_u16GetChannelReading(channel);
	}
	return (u16)(sum / AVG_SAMPLES);
}

// Get Binary State
u8 getBinaryState(u16 sensor_value, u8 sensor_index)
{
	if (sensor_value < lower_threshold[sensor_index] || sensor_value > upper_threshold[sensor_index])
		return 1;
	else
		return 0;
}

// Update Debounced States
void updateDebouncedStates(u8 *binary_states)
{
	static u8 stable_count[NUM_SENSORS] = {0};
	static u8 last_binary_states[NUM_SENSORS] = {0};

	for (u8 i = 0; i < NUM_SENSORS; i++)
	{
		u8 current_state = getBinaryState(sensor_values[i], i);
		if (current_state == last_binary_states[i])
		{
			stable_count[i]++;
		}
		else
		{
			stable_count[i] = 0;
		}

		if (stable_count[i] >= DEBOUNCE_THRESHOLD)
		{
			binary_states[i] = current_state;
			stable_count[i] = 0;
		}

		last_binary_states[i] = current_state;
	}
}

// Calculate Binary Code
u8 calculateBinaryCode(u8 *binary_states)
{
	u8 code = 0;
	for (u8 i = 0; i < NUM_SENSORS; i++)
	{
		code |= (binary_states[i] << i);
	}
	return code;
}

// Display Word, Tilt, and Binary Code
void displayWordAndTilt(const char *tilt, char **word_list, u8 binary_combination)
{
    // Clear the LCD and display tilt
    CLCD_voidClearDisplay();
    CLCD_voidSendString(tilt); // Display tilt

    // Display word from word_list
    CLCD_voidSetPosition(1, 0);
    CLCD_voidSendString(word_list[binary_combination]); // Display word

    // Use existing function to display binary code next to the word
    displayBinaryCode(binary_combination);
}


void displayBinaryCode(u8 binary_combination)
{
    char binary_string[6];
    for (u8 i = 0; i < 5; i++)
    {
        if (binary_combination & (1 << i))
        {
            binary_string[4 - i] = '1'; // If bit is set, store '1'
        }
        else
        {
            binary_string[4 - i] = '0'; // If bit is not set, store '0'
        }
    }
    binary_string[5] = '\0'; // Null-terminate the string

    CLCD_voidSetPosition(1, 12);
    CLCD_voidSendString(binary_string);
}


/* DisplayMappedValues: Display mapped accelerometer values on the CLCD for dev mode */
void DisplayMappedValues(int Acc_x, int Acc_y, int Acc_z)
{
	char buffer[16];
	CLCD_voidClearDisplay();
	sprintf(buffer, "Ax:%3d Ay:%3d", Acc_x, Acc_y);
	CLCD_voidSetPosition(0, 0);
	CLCD_voidSendString(buffer);
	sprintf(buffer, "Az:%3d", Acc_z);
	CLCD_voidSetPosition(1, 0);
	CLCD_voidSendString(buffer);
	_delay_ms(500);
}
