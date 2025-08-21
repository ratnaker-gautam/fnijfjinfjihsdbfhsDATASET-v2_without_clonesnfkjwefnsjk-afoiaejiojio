//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: dynamic
// Fitness Tracker
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define struct for tracking fitness data
typedef struct {
  char name[20];
  int age;
  float weight;
  float height;
  float bmi;
  int steps_today;
  int steps_yesterday;
} FitnessData;

// Define function to calculate BMI
float calculate_bmi(float weight, float height) {
  return weight / (height * height);
}

// Define function to print fitness data
void print_fitness_data(FitnessData data) {
  printf("Name: %s\n", data.name);
  printf("Age: %d\n", data.age);
  printf("Weight: %f\n", data.weight);
  printf("Height: %f\n", data.height);
  printf("BMI: %f\n", data.bmi);
  printf("Steps today: %d\n", data.steps_today);
  printf("Steps yesterday: %d\n", data.steps_yesterday);
}

// Define function to update fitness data
void update_fitness_data(FitnessData *data) {
  // Update steps today
  data->steps_today += 1000;

  // Update steps yesterday
  data->steps_yesterday += 1000;

  // Calculate BMI
  data->bmi = calculate_bmi(data->weight, data->height);
}

// Define function to add new fitness data
void add_fitness_data(FitnessData *data, char name[20], int age, float weight, float height) {
  strcpy(data->name, name);
  data->age = age;
  data->weight = weight;
  data->height = height;
  data->bmi = calculate_bmi(weight, height);
  data->steps_today = 0;
  data->steps_yesterday = 0;
}

// Main function
int main() {
  // Initialize fitness data
  FitnessData data;
  add_fitness_data(&data, "John Doe", 30, 70.0, 1.75);

  // Update fitness data
  update_fitness_data(&data);

  // Print fitness data
  print_fitness_data(data);

  return 0;
}