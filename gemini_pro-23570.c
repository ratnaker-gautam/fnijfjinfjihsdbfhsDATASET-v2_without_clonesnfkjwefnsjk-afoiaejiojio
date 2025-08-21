//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define some constants
#define STEPS_PER_MILE 2000
#define CALORIES_PER_HOUR 500

// Create a struct to store fitness data
typedef struct {
    int steps;
    int miles;
    int calories;
} fitness_data;

// Create a function to initialize fitness data
void init_fitness_data(fitness_data *data) {
    data->steps = 0;
    data->miles = 0;
    data->calories = 0;
}

// Create a function to update fitness data
void update_fitness_data(fitness_data *data, int steps) {
    data->steps += steps;
    data->miles = data->steps / STEPS_PER_MILE;
    data->calories = data->miles * CALORIES_PER_HOUR;
}

// Create a function to print fitness data
void print_fitness_data(fitness_data *data) {
    printf("Steps: %d\n", data->steps);
    printf("Miles: %d\n", data->miles);
    printf("Calories: %d\n", data->calories);
}

// Create a main function
int main() {
    // Initialize fitness data
    fitness_data data;
    init_fitness_data(&data);

    // Update fitness data
    srand(time(NULL));
    for (int i = 0; i < 100; i++) {
        int steps = rand() % 1000;
        update_fitness_data(&data, steps);
    }

    // Print fitness data
    print_fitness_data(&data);

    return 0;
}