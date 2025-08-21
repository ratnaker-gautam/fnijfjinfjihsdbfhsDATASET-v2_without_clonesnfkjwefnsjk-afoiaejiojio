//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: Donald Knuth
// C Fitness Tracker by Donald Knuth

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Macros
#define MAX_STEPS 100000
#define MIN_STEPS 0
#define MAX_HEART_RATE 220
#define MIN_HEART_RATE 60
#define MAX_CALORIES 1000
#define MIN_CALORIES 0

// Types
typedef struct {
  int steps;
  int heart_rate;
  int calories;
} FitnessData;

// Functions
void generate_fitness_data(FitnessData *data) {
  // Generate random steps
  data->steps = rand() % (MAX_STEPS - MIN_STEPS) + MIN_STEPS;

  // Generate random heart rate
  data->heart_rate = rand() % (MAX_HEART_RATE - MIN_HEART_RATE) + MIN_HEART_RATE;

  // Generate random calories
  data->calories = rand() % (MAX_CALORIES - MIN_CALORIES) + MIN_CALORIES;
}

void print_fitness_data(FitnessData *data) {
  printf("Steps: %d\n", data->steps);
  printf("Heart rate: %d bpm\n", data->heart_rate);
  printf("Calories burned: %d kcal\n", data->calories);
}

int main(void) {
  // Initialize random seed
  srand(time(NULL));

  // Generate fitness data
  FitnessData data;
  generate_fitness_data(&data);

  // Print fitness data
  print_fitness_data(&data);

  return 0;
}