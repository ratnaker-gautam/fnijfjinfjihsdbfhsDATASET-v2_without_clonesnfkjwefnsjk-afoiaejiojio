//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate random weather conditions
void generateWeather(int *temperature, int *precipitation, int *cloudiness) {
    // Generate random temperature between -20 and 40 degrees Celsius
    *temperature = rand() % 61 - 20;

    // Generate random precipitation between 0 and 50 mm
    *precipitation = rand() % 51;

    // Generate random cloudiness between 0 and 100%
    *cloudiness = rand() % 101;
}

// Function to print weather conditions
void printWeather(int temperature, int precipitation, int cloudiness) {
    if (temperature < 0) {
        printf("It's freezing cold at %d degrees Celsius.\n", temperature);
    } else if (temperature < 10) {
        printf("It's very cold at %d degrees Celsius.\n", temperature);
    } else if (temperature < 20) {
        printf("It's cool at %d degrees Celsius.\n", temperature);
    } else if (temperature < 30) {
        printf("It's warm at %d degrees Celsius.\n", temperature);
    } else {
        printf("It's hot at %d degrees Celsius.\n", temperature);
    }

    if (precipitation == 0) {
        printf("There is no precipitation.\n");
    } else if (precipitation < 3) {
        printf("There is light precipitation.\n");
    } else if (precipitation < 10) {
        printf("There is moderate precipitation.\n");
    } else {
        printf("There is heavy precipitation.\n");
    }

    if (cloudiness == 0) {
        printf("The sky is clear.\n");
    } else if (cloudiness < 50) {
        printf("The sky is partly cloudy.\n");
    } else if (cloudiness < 75) {
        printf("The sky is mostly cloudy.\n");
    } else {
        printf("The sky is overcast.\n");
    }
}

// Function to simulate weather for a given number of days
void simulateWeather(int days, int *temperature, int *precipitation, int *cloudiness) {
    for (int i = 0; i < days; i++) {
        // Generate random weather conditions for the day
        generateWeather(temperature, precipitation, cloudiness);

        // Print weather conditions for the day
        printf("Day %d:\n", i + 1);
        printWeather(*temperature, *precipitation, *cloudiness);
    }
}

int main() {
    // Seed random number generator with current time
    srand(time(NULL));

    // Simulate weather for 7 days
    int temperature = 0, precipitation = 0, cloudiness = 0;
    simulateWeather(7, &temperature, &precipitation, &cloudiness);

    return 0;
}