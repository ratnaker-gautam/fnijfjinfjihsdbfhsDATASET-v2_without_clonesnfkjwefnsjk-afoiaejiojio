//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

#define MAX_STEPS 10000
#define MAX_HEART_RATE 200

// Struct to hold step count and heart rate data
typedef struct {
    int steps;
    int heart_rate;
} fitness_data;

void print_fitness_data(fitness_data data) {
    printf("Steps: %d\n", data.steps);
    printf("Heart rate: %d\n", data.heart_rate);
}

int main() {
    // Initialize fitness data
    fitness_data current_data = {0, 0};

    // Initialize step count and heart rate arrays
    int steps_array[MAX_STEPS];
    int heart_rate_array[MAX_STEPS];

    // Initialize step count and heart rate arrays to zero
    for (int i = 0; i < MAX_STEPS; i++) {
        steps_array[i] = 0;
        heart_rate_array[i] = 0;
    }

    // Initialize seed for random number generator
    srand(time(NULL));

    // Simulate steps and heart rate for 10 minutes
    for (int i = 0; i < 600; i++) {
        // Generate random step count between 1 and 10
        int steps = rand() % 10 + 1;

        // Generate random heart rate between 50 and 200
        int heart_rate = rand() % (MAX_HEART_RATE - 50) + 50;

        // Add step count and heart rate to arrays
        steps_array[i] = steps;
        heart_rate_array[i] = heart_rate;

        // Update current fitness data
        current_data.steps += steps;
        current_data.heart_rate = heart_rate;

        // Print current fitness data every minute
        if (i % 60 == 0) {
            print_fitness_data(current_data);
        }
    }

    // Print total step count and heart rate
    printf("Total steps: %d\n", current_data.steps);
    printf("Average heart rate: %d\n", current_data.heart_rate);

    return 0;
}