//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps and heart rate measurements
#define MAX_STEPS 10000
#define MAX_HEART_RATE 220

// Define the data structures for the fitness tracker
typedef struct {
  int steps;
  int heart_rate;
  time_t timestamp;
} fitness_data_t;

// Define the function to generate random fitness data
fitness_data_t generate_fitness_data() {
  // Generate a random number of steps
  int steps = rand() % MAX_STEPS;

  // Generate a random heart rate
  int heart_rate = rand() % MAX_HEART_RATE;

  // Get the current timestamp
  time_t timestamp = time(NULL);

  // Return the fitness data
  return (fitness_data_t){steps, heart_rate, timestamp};
}

// Define the function to print the fitness data
void print_fitness_data(fitness_data_t data) {
  // Print the steps
  printf("Steps: %d\n", data.steps);

  // Print the heart rate
  printf("Heart rate: %d bpm\n", data.heart_rate);

  // Print the timestamp
  printf("Timestamp: %s\n", ctime(&data.timestamp));
}

// Define the main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a random fitness data
  fitness_data_t data = generate_fitness_data();

  // Print the fitness data
  print_fitness_data(data);

  return 0;
}