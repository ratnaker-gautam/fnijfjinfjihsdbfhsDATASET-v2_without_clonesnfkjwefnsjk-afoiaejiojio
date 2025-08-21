//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Create a random generator
    srand(time(NULL));

    // Define the fitness tracker's features
    int steps[100];
    int calories[100];
    int distance[100];

    // Generate random data for the fitness tracker
    for (int i = 0; i < 100; i++) {
        steps[i] = rand() % 10000;
        calories[i] = rand() % 500;
        distance[i] = rand() % 100;
    }

    // Display the fitness tracker's data
    printf("** Fitness Tracker Data **\n");
    printf("-------------------------\n");
    printf("Steps: ");
    for (int i = 0; i < 100; i++) {
        printf("%d ", steps[i]);
    }
    printf("\n");
    printf("Calories: ");
    for (int i = 0; i < 100; i++) {
        printf("%d ", calories[i]);
    }
    printf("\n");
    printf("Distance: ");
    for (int i = 0; i < 100; i++) {
        printf("%d ", distance[i]);
    }
    printf("\n");

    // Calculate the average steps, calories, and distance
    int avg_steps = 0;
    int avg_calories = 0;
    int avg_distance = 0;
    for (int i = 0; i < 100; i++) {
        avg_steps += steps[i];
        avg_calories += calories[i];
        avg_distance += distance[i];
    }
    avg_steps /= 100;
    avg_calories /= 100;
    avg_distance /= 100;

    // Display the average steps, calories, and distance
    printf("\n** Average Fitness Tracker Data **\n");
    printf("-------------------------\n");
    printf("Average Steps: %d\n", avg_steps);
    printf("Average Calories: %d\n", avg_calories);
    printf("Average Distance: %d\n", avg_distance);

    return 0;
}