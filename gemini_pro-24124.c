//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps that can be recorded
#define MAX_STEPS 10000

// Define the data structure for a step
typedef struct {
    int timestamp;
    int count;
} step_t;

// Create an array to store the steps
step_t steps[MAX_STEPS];

// Initialize the number of steps to 0
int num_steps = 0;

// Get the current timestamp
int get_timestamp() {
    // Get the current time
    time_t t = time(NULL);

    // Convert the time to a timestamp
    return (int) t;
}

// Add a step to the array
void add_step(int count) {
    // Get the current timestamp
    int timestamp = get_timestamp();

    // Check if the array is full
    if (num_steps == MAX_STEPS) {
        // The array is full, so we need to shift the steps over
        for (int i = 0; i < num_steps - 1; i++) {
            steps[i] = steps[i + 1];
        }

        // Decrement the number of steps
        num_steps--;
    }

    // Add the new step to the array
    steps[num_steps].timestamp = timestamp;
    steps[num_steps].count = count;

    // Increment the number of steps
    num_steps++;
}

// Print the steps to the console
void print_steps() {
    // Print the header
    printf("Timestamp\tCount\n");

    // Print the steps
    for (int i = 0; i < num_steps; i++) {
        printf("%d\t%d\n", steps[i].timestamp, steps[i].count);
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Add some random steps to the array
    for (int i = 0; i < 100; i++) {
        add_step(rand() % 100);
    }

    // Print the steps to the console
    print_steps();

    return 0;
}