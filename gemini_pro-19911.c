//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of temperature readings
    int temperatures[100];

    // Generate random temperature readings
    for (int i = 0; i < 100; i++) {
        temperatures[i] = rand() % 100;
    }

    // Print the temperature readings
    printf("Here are the temperature readings:\n");
    for (int i = 0; i < 100; i++) {
        printf("%d degrees Celsius\n", temperatures[i]);
    }

    // Find the maximum temperature reading
    int max_temp = temperatures[0];
    for (int i = 1; i < 100; i++) {
        if (temperatures[i] > max_temp) {
            max_temp = temperatures[i];
        }
    }

    // Print the maximum temperature reading
    printf("The maximum temperature reading is %d degrees Celsius.\n", max_temp);

    // Find the minimum temperature reading
    int min_temp = temperatures[0];
    for (int i = 1; i < 100; i++) {
        if (temperatures[i] < min_temp) {
            min_temp = temperatures[i];
        }
    }

    // Print the minimum temperature reading
    printf("The minimum temperature reading is %d degrees Celsius.\n", min_temp);

    // Calculate the average temperature reading
    int avg_temp = 0;
    for (int i = 0; i < 100; i++) {
        avg_temp += temperatures[i];
    }
    avg_temp /= 100;

    // Print the average temperature reading
    printf("The average temperature reading is %d degrees Celsius.\n", avg_temp);

    // Print a funny message
    printf("Stay cool, my friends!\n");

    return 0;
}