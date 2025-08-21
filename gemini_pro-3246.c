//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the fitness tracker data structure
typedef struct {
    int steps;
    int calories;
    int distance;
    int heart_rate;
    time_t timestamp;
} fitness_data;

// Define the fitness tracker functions
void init_fitness_data(fitness_data *data);
void update_fitness_data(fitness_data *data, int steps, int calories, int distance, int heart_rate);
void print_fitness_data(fitness_data *data);

// Main function
int main() {
    // Initialize the fitness tracker
    fitness_data data;
    init_fitness_data(&data);

    // Simulate some fitness activity
    int i;
    for (i = 0; i < 100; i++) {
        // Generate random fitness data
        int steps = rand() % 1000;
        int calories = rand() % 100;
        int distance = rand() % 10;
        int heart_rate = rand() % 100;

        // Update the fitness tracker
        update_fitness_data(&data, steps, calories, distance, heart_rate);
    }

    // Print the fitness data
    print_fitness_data(&data);

    return 0;
}

// Initialize the fitness tracker data
void init_fitness_data(fitness_data *data) {
    data->steps = 0;
    data->calories = 0;
    data->distance = 0;
    data->heart_rate = 0;
    data->timestamp = time(NULL);
}

// Update the fitness tracker data
void update_fitness_data(fitness_data *data, int steps, int calories, int distance, int heart_rate) {
    data->steps += steps;
    data->calories += calories;
    data->distance += distance;
    data->heart_rate += heart_rate;
    data->timestamp = time(NULL);
}

// Print the fitness data
void print_fitness_data(fitness_data *data) {
    printf("Steps: %d\n", data->steps);
    printf("Calories: %d\n", data->calories);
    printf("Distance: %d\n", data->distance);
    printf("Heart rate: %d\n", data->heart_rate);
    printf("Timestamp: %s\n", ctime(&data->timestamp));
}