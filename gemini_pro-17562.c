//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the maximum number of temperature readings
#define MAX_READINGS 100

// Define the minimum and maximum temperatures
#define MIN_TEMP -20.0
#define MAX_TEMP 50.0

// Create an array to store the temperature readings
double readings[MAX_READINGS];

// Get a random temperature reading
double get_temperature() {
  // Generate a random number between 0 and 1
  double r = (double)rand() / (double)RAND_MAX;

  // Convert the random number to a temperature reading between MIN_TEMP and MAX_TEMP
  double temp = MIN_TEMP + r * (MAX_TEMP - MIN_TEMP);

  return temp;
}

// Calculate the average temperature
double get_average_temperature() {
  // Calculate the sum of the temperature readings
  double sum = 0.0;
  for (int i = 0; i < MAX_READINGS; i++) {
    sum += readings[i];
  }

  // Calculate the average temperature
  double avg = sum / MAX_READINGS;

  return avg;
}

// Calculate the standard deviation of the temperature readings
double get_standard_deviation() {
  // Calculate the average temperature
  double avg = get_average_temperature();

  // Calculate the sum of the squared deviations from the average
  double sum_of_squared_deviations = 0.0;
  for (int i = 0; i < MAX_READINGS; i++) {
    sum_of_squared_deviations += pow(readings[i] - avg, 2);
  }

  // Calculate the standard deviation
  double std = sqrt(sum_of_squared_deviations / (MAX_READINGS - 1));

  return std;
}

// Print the temperature readings, average temperature, and standard deviation
void print_results() {
  printf("Temperature readings:\n");
  for (int i = 0; i < MAX_READINGS; i++) {
    printf("%f\n", readings[i]);
  }

  printf("\nAverage temperature: %f\n", get_average_temperature());
  printf("Standard deviation: %f\n", get_standard_deviation());
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Get the temperature readings
  for (int i = 0; i < MAX_READINGS; i++) {
    readings[i] = get_temperature();
  }

  // Print the results
  print_results();

  return 0;
}