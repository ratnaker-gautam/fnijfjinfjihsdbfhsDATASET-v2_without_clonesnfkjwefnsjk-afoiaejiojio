//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants for activity intensity levels.
#define SEDENTARY 0
#define LIGHT 1
#define MODERATE 2
#define VIGOROUS 3

// Constants for time spent in each activity intensity level (in minutes).
#define SEDENTARY_TIME 60
#define LIGHT_TIME 30
#define MODERATE_TIME 15
#define VIGOROUS_TIME 10

// Main function.
int main() {
    // Seed the random number generator.
    srand(time(NULL));

    // Initialize the activity intensity levels and time spent in each level.
    int intensityLevels[] = {SEDENTARY, LIGHT, MODERATE, VIGOROUS};
    int timeSpent[] = {SEDENTARY_TIME, LIGHT_TIME, MODERATE_TIME, VIGOROUS_TIME};

    // Create an array to store the total time spent in each activity intensity level.
    int totalTimeSpent[] = {0, 0, 0, 0};

    // Loop through each activity intensity level.
    for (int i = 0; i < 4; i++) {
        // Get the total time spent in the current activity intensity level.
        int totalTime = 0;
        for (int j = 0; j < timeSpent[i]; j++) {
            // Generate a random time spent in the current activity intensity level.
            int time = rand() % 60;
            totalTime += time;
        }

        // Add the total time spent in the current activity intensity level to the total time spent array.
        totalTimeSpent[i] = totalTime;
    }

    // Print the total time spent in each activity intensity level.
    printf("Total time spent in each activity intensity level:\n");
    for (int i = 0; i < 4; i++) {
        printf("%s: %d minutes\n", intensityLevels[i], totalTimeSpent[i]);
    }

    return 0;
}