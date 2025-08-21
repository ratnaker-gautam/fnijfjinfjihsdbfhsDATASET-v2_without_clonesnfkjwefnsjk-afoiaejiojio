//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps per day that the user can take.
#define MAX_STEPS_PER_DAY 10000

// Define the maximum number of calories that the user can burn per day.
#define MAX_CALORIES_PER_DAY 2000

// Define the number of days that the user wants to track their fitness.
#define NUM_DAYS 7

// Define the structure that will store the user's fitness data.
typedef struct {
    int steps[NUM_DAYS];
    int calories[NUM_DAYS];
} fitness_data;

// Function to generate random fitness data for the user.
void generate_fitness_data(fitness_data *data) {
    // Seed the random number generator.
    srand(time(NULL));

    // Generate random fitness data for each day.
    for (int i = 0; i < NUM_DAYS; i++) {
        data->steps[i] = rand() % MAX_STEPS_PER_DAY;
        data->calories[i] = rand() % MAX_CALORIES_PER_DAY;
    }
}

// Function to print the user's fitness data.
void print_fitness_data(fitness_data *data) {
    // Print the user's fitness data for each day.
    printf("Fitness Data:\n");
    printf("Steps: ");
    for (int i = 0; i < NUM_DAYS; i++) {
        printf("%d ", data->steps[i]);
    }
    printf("\nCalories: ");
    for (int i = 0; i < NUM_DAYS; i++) {
        printf("%d ", data->calories[i]);
    }
    printf("\n");
}

// Main function.
int main() {
    // Create a fitness data structure to store the user's fitness data.
    fitness_data data;

    // Generate random fitness data for the user.
    generate_fitness_data(&data);

    // Print the user's fitness data.
    print_fitness_data(&data);

    return 0;
}