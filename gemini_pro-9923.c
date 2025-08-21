//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: Ada Lovelace
// Ada Lovelace-inspired C Temperature Monitor Example Program

// Import necessary libraries
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define MAX_TEMP 100
#define MIN_TEMP 0
#define TEMP_INTERVAL 5

// Define function prototypes
double getTemperature();
void displayTemperature(double temp);
void logTemperature(double temp);

// Main program
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Get the initial temperature
  double temp = getTemperature();

  // Display the initial temperature
  displayTemperature(temp);

  // Log the initial temperature
  logTemperature(temp);

  // Loop forever, monitoring the temperature
  while (1) {
    // Get the current temperature
    temp = getTemperature();

    // Display the current temperature
    displayTemperature(temp);

    // Log the current temperature
    logTemperature(temp);

    // Wait for the next interval
    sleep(TEMP_INTERVAL);
  }

  return 0;
}

// Function to get the temperature
double getTemperature() {
  // Generate a random temperature between MIN_TEMP and MAX_TEMP
  double temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

  return temp;
}

// Function to display the temperature
void displayTemperature(double temp) {
  // Print the temperature to the console
  printf("Current temperature: %.2f degrees Celsius\n", temp);
}

// Function to log the temperature
void logTemperature(double temp) {
  // Open the log file
  FILE *fp = fopen("temperature_log.txt", "a");

  // Write the temperature to the log file
  fprintf(fp, "%.2f degrees Celsius\n", temp);

  // Close the log file
  fclose(fp);
}