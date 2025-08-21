//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps and heart rate values to store
#define MAX_STEPS 1000
#define MAX_HR 1000

// Define the structure to store fitness data
typedef struct fitness_data {
    int steps[MAX_STEPS];
    int heart_rate[MAX_HR];
    int num_steps;
    int num_hr;
} fitness_data;

// Define the function to generate random fitness data
void generate_fitness_data(fitness_data *data) {
    // Seed the random number generator
    srand(time(NULL));

    // Generate random steps
    for (int i = 0; i < MAX_STEPS; i++) {
        data->steps[i] = rand() % 10000;
    }

    // Generate random heart rate values
    for (int i = 0; i < MAX_HR; i++) {
        data->heart_rate[i] = rand() % 200;
    }

    // Set the number of steps and heart rate values
    data->num_steps = MAX_STEPS;
    data->num_hr = MAX_HR;
}

// Define the function to print the fitness data
void print_fitness_data(fitness_data *data) {
    // Print the steps
    printf("Steps:\n");
    for (int i = 0; i < data->num_steps; i++) {
        printf("%d ", data->steps[i]);
    }
    printf("\n");

    // Print the heart rate values
    printf("Heart rate:\n");
    for (int i = 0; i < data->num_hr; i++) {
        printf("%d ", data->heart_rate[i]);
    }
    printf("\n");
}

// Define the main function
int main() {
    // Create a fitness_data structure
    fitness_data data;

    // Generate random fitness data
    generate_fitness_data(&data);

    // Print the fitness data
    print_fitness_data(&data);

    return 0;
}