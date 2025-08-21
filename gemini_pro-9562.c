//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps and calories that can be tracked
#define MAX_STEPS 100000
#define MAX_CALORIES 5000

// Create a struct to store the fitness data
typedef struct {
    int steps;
    int calories;
} fitness_data_t;

// Create a function to initialize the fitness data
void init_fitness_data(fitness_data_t *data) {
    data->steps = 0;
    data->calories = 0;
}

// Create a function to increment the steps
void increment_steps(fitness_data_t *data) {
    data->steps++;
}

// Create a function to increment the calories
void increment_calories(fitness_data_t *data) {
    data->calories++;
}

// Create a function to print the fitness data
void print_fitness_data(fitness_data_t *data) {
    printf("Steps: %d\n", data->steps);
    printf("Calories: %d\n", data->calories);
}

// Create a function to generate a random fitness data
void generate_random_fitness_data(fitness_data_t *data) {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random number of steps
    data->steps = rand() % MAX_STEPS;

    // Generate a random number of calories
    data->calories = rand() % MAX_CALORIES;
}

// Create a function to main
int main() {
    // Create a fitness data object
    fitness_data_t data;

    // Initialize the fitness data
    init_fitness_data(&data);

    // Generate a random fitness data
    generate_random_fitness_data(&data);

    // Print the fitness data
    print_fitness_data(&data);

    return 0;
}