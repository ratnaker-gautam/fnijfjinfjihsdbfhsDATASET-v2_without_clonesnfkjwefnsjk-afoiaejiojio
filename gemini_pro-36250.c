//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAX_STEPS 10000
#define MAX_HEART_RATE 220

// Data structures
typedef struct FitnessData {
    int steps;
    int heart_rate;
    time_t timestamp;
} FitnessData;

// Function declarations
void generate_fitness_data(FitnessData *data);
void print_fitness_data(FitnessData data);

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Generate fitness data
    FitnessData data;
    generate_fitness_data(&data);

    // Print fitness data
    print_fitness_data(data);

    return 0;
}

// Function to generate fitness data
void generate_fitness_data(FitnessData *data) {
    // Generate steps
    data->steps = rand() % MAX_STEPS;

    // Generate heart rate
    data->heart_rate = rand() % MAX_HEART_RATE;

    // Generate timestamp
    data->timestamp = time(NULL);
}

// Function to print fitness data
void print_fitness_data(FitnessData data) {
    // Print steps
    printf("Steps: %d\n", data.steps);

    // Print heart rate
    printf("Heart rate: %d bpm\n", data.heart_rate);

    // Print timestamp
    printf("Timestamp: %s", ctime(&data.timestamp));
}