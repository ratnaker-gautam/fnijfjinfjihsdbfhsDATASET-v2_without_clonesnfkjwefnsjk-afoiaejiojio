//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 10
#define MIN_TEMP -20
#define MAX_TEMP 50

int main() {
    srand(time(NULL)); // Seed RNG with current time
    int temperatures[NUM_DAYS]; // Array to store temperatures
    int current_day = 0; // Index for current day
    int sum = 0; // Sum of temperatures
    int average; // Average temperature

    printf("\n-------------------------------------\n");
    printf("| Retro Weather Simulation Program |\n");
    printf("-------------------------------------\n");

    // Initialize temperatures with random values
    for (int i = 0; i < NUM_DAYS; i++) {
        temperatures[i] = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        sum += temperatures[i];
        printf("| Day %2d: %3d°C |\n", i + 1, temperatures[i]);
    }

    current_day++; // Increment index for current day
    temperatures[current_day] = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP; // Get current temperature
    sum += temperatures[current_day];

    average = sum / NUM_DAYS; // Calculate average temperature

    printf("\n| Current Day: %2d | Current Temperature: %3d°C |\n", current_day + 1, temperatures[current_day]);
    printf("-------------------------------------\n");

    if (average < 0) {
        printf("| It's freezing out there! |\n");
    } else if (average <= 10) {
        printf("| It's chilly outside. |\n");
    } else if (average <= 20) {
        printf("| The weather is pleasant. |\n");
    } else if (average <= 30) {
        printf("| It's warm outside. |\n");
    } else {
        printf("| It's really hot today! |\n");
    }

    printf("| Average temperature for the past %d days: %d°C |\n", NUM_DAYS, average);

    return 0;
}