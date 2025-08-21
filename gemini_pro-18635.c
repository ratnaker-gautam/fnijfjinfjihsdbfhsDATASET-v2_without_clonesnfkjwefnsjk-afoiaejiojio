//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Create an array to store the temperature readings.
    int temperatures[100];

    // Generate the temperature readings.
    for (int i = 0; i < 100; i++) {
        temperatures[i] = rand() % 100 + 1;
    }

    // Print the temperature readings.
    printf("Temperature readings:\n");
    for (int i = 0; i < 100; i++) {
        printf("%d\n", temperatures[i]);
    }

    // Calculate the average temperature.
    int averageTemperature = 0;
    for (int i = 0; i < 100; i++) {
        averageTemperature += temperatures[i];
    }
    averageTemperature /= 100;

    // Print the average temperature.
    printf("\nAverage temperature: %d\n", averageTemperature);

    // Find the highest temperature.
    int highestTemperature = temperatures[0];
    for (int i = 1; i < 100; i++) {
        if (temperatures[i] > highestTemperature) {
            highestTemperature = temperatures[i];
        }
    }

    // Print the highest temperature.
    printf("\nHighest temperature: %d\n", highestTemperature);

    // Find the lowest temperature.
    int lowestTemperature = temperatures[0];
    for (int i = 1; i < 100; i++) {
        if (temperatures[i] < lowestTemperature) {
            lowestTemperature = temperatures[i];
        }
    }

    // Print the lowest temperature.
    printf("\nLowest temperature: %d\n", lowestTemperature);

    return 0;
}