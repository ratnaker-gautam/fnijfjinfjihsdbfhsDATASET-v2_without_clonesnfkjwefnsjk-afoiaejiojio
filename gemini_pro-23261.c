//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps and heart rate values
#define MAX_STEPS 10000
#define MAX_HEART_RATE 220

// Define the data structure for the fitness tracker
typedef struct {
    int steps;
    int heart_rate;
    time_t timestamp;
} fitness_data_t;

// Function to generate random fitness data
fitness_data_t generate_fitness_data() {
    fitness_data_t data;
    data.steps = rand() % MAX_STEPS;
    data.heart_rate = rand() % MAX_HEART_RATE;
    data.timestamp = time(NULL);
    return data;
}

// Function to print fitness data
void print_fitness_data(fitness_data_t data) {
    printf("Steps: %d\n", data.steps);
    printf("Heart rate: %d bpm\n", data.heart_rate);
    printf("Timestamp: %s\n", ctime(&data.timestamp));
}

// Main function
int main() {
    // Initialize the fitness tracker
    fitness_data_t tracker;

    // Generate random fitness data
    tracker = generate_fitness_data();

    // Print the fitness data
    while (1) {
        print_fitness_data(tracker);

        // Wait for 1 second before generating new data
        sleep(1);

        // Generate new fitness data
        tracker = generate_fitness_data();
    }

    return 0;
}