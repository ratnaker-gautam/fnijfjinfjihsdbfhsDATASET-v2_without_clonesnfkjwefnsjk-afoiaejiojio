//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: irregular
// "Why so serious?" - Joker, The Dark Knight

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // The user's fitness data
    int steps = 0;
    int calories = 0;
    int distance = 0;
    int heartRate = 0;

    // The main loop
    while (1) {
        // Get a random number
        int random = rand() % 100;

        // Simulate the user taking a step
        if (random < 50) {
            steps++;
            calories += 2;
            distance += 10;
        }

        // Simulate the user's heart rate increasing
        if (random < 25) {
            heartRate += 5;
        }

        // Simulate the user's heart rate decreasing
        if (random < 10) {
            heartRate -= 5;
        }

        // Display the user's fitness data
        printf("Steps: %d\n", steps);
        printf("Calories: %d\n", calories);
        printf("Distance: %d\n", distance);
        printf("Heart Rate: %d\n", heartRate);

        // Sleep for 1 second
        sleep(1);
    }

    // Return 0 to indicate success
    return 0;
}