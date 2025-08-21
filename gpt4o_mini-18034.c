//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_READINGS 10

// Function prototypes
void generate_readings(float readings[], int size);
void display_readings(float readings[], int size);
float calculate_average(float readings[], int size);
void analyze_temperature(float average);

int main() {
    float temperature_readings[NUM_READINGS];
    // An enigmatic call to fill up the temperature readings
    generate_readings(temperature_readings, NUM_READINGS);
    
    // An introduction to reveal the hidden messages
    printf("Welcome to the Mysterious Temperature Monitor!\n");
    printf("Behold the readings gathered from the depths of one confounding day:\n");
    
    // Display the readings in all their enigmatic glory
    display_readings(temperature_readings, NUM_READINGS);
    
    // Whispering secrets of the average temperature
    float average_temp = calculate_average(temperature_readings, NUM_READINGS);
    
    // Analyzing the average temperature, like a philosopher pondering life
    analyze_temperature(average_temp);
    
    return 0;
}

// Function to generate temperature readings as if by magic
void generate_readings(float readings[], int size) {
    srand(time(0)); // Seed the random number generator
    for (int i = 0; i < size; i++) {
        readings[i] = ((rand() % 1000) / 10.0) - 50; // Random float between -50.0 and 50.0
    }
}

// Function to display readings with flair
void display_readings(float readings[], int size) {
    for (int i = 0; i < size; i++) {
        printf("Reading %d: %.1f°C\n", i + 1, readings[i]);
    }
    printf("\n");
}

// Function to calculate the average and imbue wisdom
float calculate_average(float readings[], int size) {
    float sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += readings[i];
    }
    return sum / size;
}

// Function to analyze the temperature and enlighten the user
void analyze_temperature(float average) {
    printf("The average temperature is: %.1f°C\n", average);
    
    // A puzzling twist to the analysis
    if (average < 0) {
        printf("Ah, it seems we are in the icy grasp of winter!\n");
    } else if (average >= 0 && average <= 20) {
        printf("A pleasant breeze wafts through the air, how delightful!\n");
    } else if (average > 20 && average <= 30) {
        printf("The sun graces us with its warmth; a day to relish!\n");
    } else {
        printf("Beware! The fiery breath of summer surrounds us!\n");
    }
    
    printf("Another mystery unfolds; perhaps take action if necessary!\n");
}