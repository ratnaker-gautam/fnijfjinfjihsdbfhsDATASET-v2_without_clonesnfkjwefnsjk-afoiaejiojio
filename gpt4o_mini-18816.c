//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEMP 100
#define MIN_TEMP 0
#define TEMP_RANGE (MAX_TEMP - MIN_TEMP + 1)

// Function declarations
void display_temperature(float temp);
float generate_random_temp();

int main() {
    // Seed for random number generation
    srand(time(NULL));
    
    // Initialize temperature variable
    float current_temp = 0.0;
    
    printf("---- C Temp Monitor ----\n");
    printf("Monitoring temperature...\n");
    
    while (1) {
        // Generate a random temperature value
        current_temp = generate_random_temp();
        
        // Display the temperature
        display_temperature(current_temp);
        
        // Sleep for 2 seconds before the next reading
        sleep(2);
    }
    
    return 0;
}

// Function to generate random temperature values
float generate_random_temp() {
    return MIN_TEMP + (rand() % TEMP_RANGE) + (float)(rand() % 100) / 100;
}

// Function to display current temperature
void display_temperature(float temp) {
    // Display the temperature with a precision of 2 decimal points
    printf("Current Temperature: %.2f °C\n", temp);
    
    // Condition to check temperature ranges
    if (temp < 20.0) {
        printf("Status: Cold!\n");
    } else if (temp <= 25.0) {
        printf("Status: Comfortable\n");
    } else if (temp <= 30.0) {
        printf("Status: Warm\n");
    } else {
        printf("Status: Hot!\n");
    }
    
    // Check for out of range temperature
    if (temp > MAX_TEMP) {
        printf("Warning: Temperature exceeds maximum threshold!\n");
    } else if (temp < MIN_TEMP) {
        printf("Warning: Temperature falls below minimum threshold!\n");
    }
}