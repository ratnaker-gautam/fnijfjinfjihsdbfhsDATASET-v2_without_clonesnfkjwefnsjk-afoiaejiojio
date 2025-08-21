//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of temperature readings
#define MAX_READINGS 100

// Define the minimum and maximum temperature values
#define MIN_TEMP -50
#define MAX_TEMP 50

// Define the temperature monitoring interval (in seconds)
#define MONITORING_INTERVAL 1

// Define the file name for the temperature log
#define LOG_FILE "temperature.log"

// Create a struct to store temperature readings
typedef struct {
  time_t timestamp;
  float temperature;
} TemperatureReading;

// Create an array to store temperature readings
TemperatureReading readings[MAX_READINGS];

// Create a variable to store the number of temperature readings
int num_readings = 0;

// Create a function to generate a random temperature reading
float generate_temperature() {
  return (float)(MIN_TEMP + rand() % (MAX_TEMP - MIN_TEMP + 1));
}

// Create a function to log a temperature reading to a file
void log_temperature(TemperatureReading reading) {
  FILE *file = fopen(LOG_FILE, "a+");
  if (file == NULL) {
    perror("Error opening log file");
    return;
  }

  fprintf(file, "%ld,%.2f\n", reading.timestamp, reading.temperature);

  fclose(file);
}

// Create a function to start the temperature monitoring process
void start_monitoring() {
  // Initialize the random number generator
  srand(time(NULL));

  // Start the monitoring loop
  while (1) {
    // Generate a temperature reading
    TemperatureReading reading;
    reading.timestamp = time(NULL);
    reading.temperature = generate_temperature();

    // Store the temperature reading in the array
    readings[num_readings] = reading;
    num_readings++;

    // Log the temperature reading to a file
    log_temperature(reading);

    // Sleep for the monitoring interval
    sleep(MONITORING_INTERVAL);
  }
}

// Create a function to print the temperature readings to the console
void print_readings() {
  for (int i = 0; i < num_readings; i++) {
    printf("%ld,%.2f\n", readings[i].timestamp, readings[i].temperature);
  }
}

// Create a function to get the average temperature
float get_average_temperature() {
  float sum = 0;
  for (int i = 0; i < num_readings; i++) {
    sum += readings[i].temperature;
  }

  return sum / num_readings;
}

// Create a function to get the maximum temperature
float get_max_temperature() {
  float max = readings[0].temperature;
  for (int i = 1; i < num_readings; i++) {
    if (readings[i].temperature > max) {
      max = readings[i].temperature;
    }
  }

  return max;
}

// Create a function to get the minimum temperature
float get_min_temperature() {
  float min = readings[0].temperature;
  for (int i = 1; i < num_readings; i++) {
    if (readings[i].temperature < min) {
      min = readings[i].temperature;
    }
  }

  return min;
}

// Create a function to print the temperature statistics to the console
void print_statistics() {
  printf("Average temperature: %.2f\n", get_average_temperature());
  printf("Maximum temperature: %.2f\n", get_max_temperature());
  printf("Minimum temperature: %.2f\n", get_min_temperature());
}

// Create a function to main
int main() {
  // Start the temperature monitoring process
  start_monitoring();

  // Print the temperature readings to the console
  print_readings();

  // Print the temperature statistics to the console
  print_statistics();

  return 0;
}