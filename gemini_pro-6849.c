//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Structure to store fitness data
typedef struct fitness_data {
    int steps;
    int calories_burned;
    int distance_traveled;
    int heart_rate;
    time_t timestamp;
} fitness_data;

// Function to generate random fitness data
fitness_data generate_fitness_data() {
    // Create a new fitness data struct
    fitness_data data;

    // Generate random values for each field
    data.steps = rand() % 10000;
    data.calories_burned = rand() % 500;
    data.distance_traveled = rand() % 10;
    data.heart_rate = rand() % 150;
    data.timestamp = time(NULL);

    // Return the fitness data struct
    return data;
}

// Function to print fitness data
void print_fitness_data(fitness_data data) {
    // Print each field of the fitness data struct
    printf("Steps: %d\n", data.steps);
    printf("Calories Burned: %d\n", data.calories_burned);
    printf("Distance Traveled: %d\n", data.distance_traveled);
    printf("Heart Rate: %d\n", data.heart_rate);
    printf("Timestamp: %s\n", ctime(&data.timestamp));
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate 10 random fitness data points
    fitness_data data[10];
    for (int i = 0; i < 10; i++) {
        data[i] = generate_fitness_data();
    }

    // Print the fitness data points
    for (int i = 0; i < 10; i++) {
        print_fitness_data(data[i]);
        printf("\n");
    }

    return 0;
}