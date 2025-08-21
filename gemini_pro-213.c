//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps that can be recorded.
#define MAX_STEPS 10000

// Define the maximum number of heart rate readings that can be recorded.
#define MAX_HEART_RATE_READINGS 100

// Define the maximum number of sleep cycles that can be recorded.
#define MAX_SLEEP_CYCLES 10

// Define the structure that will be used to store the fitness data.
typedef struct {
  int steps[MAX_STEPS];
  int heart_rate_readings[MAX_HEART_RATE_READINGS];
  int sleep_cycles[MAX_SLEEP_CYCLES];
} fitness_data_t;

// Define the function that will be used to generate random fitness data.
void generate_random_fitness_data(fitness_data_t *fitness_data) {
  // Generate random steps data.
  for (int i = 0; i < MAX_STEPS; i++) {
    fitness_data->steps[i] = rand() % 10000;
  }

  // Generate random heart rate readings data.
  for (int i = 0; i < MAX_HEART_RATE_READINGS; i++) {
    fitness_data->heart_rate_readings[i] = rand() % 200;
  }

  // Generate random sleep cycles data.
  for (int i = 0; i < MAX_SLEEP_CYCLES; i++) {
    fitness_data->sleep_cycles[i] = rand() % 10;
  }
}

// Define the function that will be used to print the fitness data.
void print_fitness_data(fitness_data_t *fitness_data) {
  // Print the steps data.
  printf("Steps:\n");
  for (int i = 0; i < MAX_STEPS; i++) {
    printf("%d\n", fitness_data->steps[i]);
  }

  // Print the heart rate readings data.
  printf("Heart rate readings:\n");
  for (int i = 0; i < MAX_HEART_RATE_READINGS; i++) {
    printf("%d\n", fitness_data->heart_rate_readings[i]);
  }

  // Print the sleep cycles data.
  printf("Sleep cycles:\n");
  for (int i = 0; i < MAX_SLEEP_CYCLES; i++) {
    printf("%d\n", fitness_data->sleep_cycles[i]);
  }
}

// Define the main function.
int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Create a fitness data structure.
  fitness_data_t fitness_data;

  // Generate random fitness data.
  generate_random_fitness_data(&fitness_data);

  // Print the fitness data.
  print_fitness_data(&fitness_data);

  return 0;
}