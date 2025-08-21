//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: intelligent
// Fitness Tracker Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define struct for fitness data
typedef struct {
  char name[20];
  int age;
  int weight;
  int height;
  int activity_level;
  int daily_steps;
  int calories_consumed;
  int calories_burned;
} FitnessData;

// Function to calculate BMI
float calculateBMI(int weight, int height) {
  return (float) weight / (height * height);
}

// Function to calculate daily calorie needs
int calculateDailyCalories(int age, int weight, int height, int activity_level) {
  return 10 * weight + 6.25 * height - 5 * age + 5;
}

// Function to calculate daily step goal
int calculateDailySteps(int age, int activity_level) {
  return 10000 * activity_level;
}

// Function to calculate calories burned
int calculateCaloriesBurned(int activity_level) {
  return 500 * activity_level;
}

// Function to calculate total daily calories
int calculateTotalDailyCalories(int calories_consumed, int calories_burned) {
  return calories_consumed - calories_burned;
}

// Function to display fitness data
void displayFitnessData(FitnessData data) {
  printf("Name: %s\n", data.name);
  printf("Age: %d\n", data.age);
  printf("Weight: %d\n", data.weight);
  printf("Height: %d\n", data.height);
  printf("Activity Level: %d\n", data.activity_level);
  printf("Daily Steps: %d\n", data.daily_steps);
  printf("Calories Consumed: %d\n", data.calories_consumed);
  printf("Calories Burned: %d\n", data.calories_burned);
  printf("Total Daily Calories: %d\n", calculateTotalDailyCalories(data.calories_consumed, data.calories_burned));
}

// Main function
int main() {
  FitnessData data;
  strcpy(data.name, "John Doe");
  data.age = 25;
  data.weight = 70;
  data.height = 170;
  data.activity_level = 3;
  data.daily_steps = 0;
  data.calories_consumed = 0;
  data.calories_burned = 0;

  // Calculate BMI
  float bmi = calculateBMI(data.weight, data.height);

  // Calculate daily calorie needs
  int daily_calories = calculateDailyCalories(data.age, data.weight, data.height, data.activity_level);

  // Calculate daily step goal
  int daily_steps_goal = calculateDailySteps(data.age, data.activity_level);

  // Calculate calories burned
  int calories_burned = calculateCaloriesBurned(data.activity_level);

  // Calculate total daily calories
  int total_daily_calories = calculateTotalDailyCalories(data.calories_consumed, data.calories_burned);

  // Display fitness data
  displayFitnessData(data);

  return 0;
}