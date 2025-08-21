//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_READINGS 100

// Function to simulate temperature reading
float getTemperature() {
    // Simulating a temperature value between -10.0 and 50.0
    return (float)(rand() % 6000) / 100 - 10.0; // Generates between -10.0 to 50.0
}

// Function to categorize temperature
const char* categorizeTemperature(float temp) {
    if (temp < 0) {
        return "Freezing";
    } else if (temp >= 0 && temp < 15) {
        return "Cold";
    } else if (temp >= 15 && temp < 25) {
        return "Comfortable";
    } else if (temp >= 25 && temp < 35) {
        return "Warm";
    } else {
        return "Hot";
    }
}

// Function to display temperature information
void displayTemperature(float temp, const char* category) {
    printf("Current Temperature: %.2f °C | Category: %s\n", temp, category);
}

int main() {
    srand(time(NULL)); // Initialize random seed
    float readings[MAX_READINGS];
    int count = 0;

    printf("Welcome to the Temperature Monitor!\n");
    printf("Press Ctrl+C to stop monitoring.\n\n");

    while (count < MAX_READINGS) {
        float currentTemp = getTemperature();
        const char* category = categorizeTemperature(currentTemp);
        
        displayTemperature(currentTemp, category);

        // Store reading
        readings[count] = currentTemp;
        count++;

        // Pause for a second
        sleep(1);
    }

    printf("\nMaximum readings reached. Summary of recorded temperatures:\n");
    for (int i = 0; i < count; i++) {
        printf("Reading %d: %.2f °C - Category: %s\n", i + 1, readings[i], categorizeTemperature(readings[i]));
    }

    printf("Thanks for using the Temperature Monitor! Stay Safe!\n");
    return 0;
}