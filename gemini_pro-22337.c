//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: introspective
// Fitness tracker introspection

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Data structure to store fitness data
typedef struct FitnessData {
  int steps;
  int calories;
  int distance;
  int heart_rate;
} FitnessData;

// Function to generate random fitness data
FitnessData generate_fitness_data() {
  FitnessData data;
  data.steps = rand() % 10000;
  data.calories = rand() % 1000;
  data.distance = rand() % 100;
  data.heart_rate = rand() % 150;
  return data;
}

// Function to print fitness data
void print_fitness_data(FitnessData data) {
  printf("Steps: %d\n", data.steps);
  printf("Calories: %d\n", data.calories);
  printf("Distance: %d\n", data.distance);
  printf("Heart rate: %d\n", data.heart_rate);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate random fitness data
  FitnessData data = generate_fitness_data();

  // Print fitness data
  print_fitness_data(data);

  // Reflect on the fitness data
  printf("I wonder what my fitness data says about me?\n");
  if (data.steps > 10000) {
    printf("I must be a very active person!\n");
  } else if (data.steps > 5000) {
    printf("I'm probably getting enough exercise, but I could do better.\n");
  } else {
    printf("I need to be more active.\n");
  }

  if (data.calories > 2000) {
    printf("I'm probably eating too many calories.\n");
  } else if (data.calories > 1500) {
    printf("I'm probably eating the right amount of calories.\n");
  } else {
    printf("I'm probably not eating enough calories.\n");
  }

  if (data.distance > 10) {
    printf("I must be running or cycling a lot!\n");
  } else if (data.distance > 5) {
    printf("I'm probably getting enough exercise, but I could do better.\n");
  } else {
    printf("I need to be more active.\n");
  }

  if (data.heart_rate > 120) {
    printf("I must be working out hard!\n");
  } else if (data.heart_rate > 100) {
    printf("I'm probably getting enough exercise, but I could do better.\n");
  } else {
    printf("I need to be more active.\n");
  }

  return 0;
}