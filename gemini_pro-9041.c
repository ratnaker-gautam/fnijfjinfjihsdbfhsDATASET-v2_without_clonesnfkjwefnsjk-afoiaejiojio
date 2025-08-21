//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_TEMP 100 // Maximum allowable temperature in Celsius
#define MIN_TEMP 0 // Minimum allowable temperature in Celsius
#define TEMP_CHECK_INTERVAL 10 // Temperature check interval in seconds

int main() {
  // Get the temperature sensor file
  FILE *temp_file = fopen("/sys/class/thermal/thermal_zone0/temp", "r");
  if (temp_file == NULL) {
    perror("Error opening temperature sensor file");
    return EXIT_FAILURE;
  }

  // Initialize variables
  char temp_string[6]; // Buffer to store the temperature string
  float temperature; // Temperature in Celsius
  int alarm_flag = 0; // Flag to indicate if the temperature is outside the allowed range

  // Main loop
  while (1) {
    // Read the temperature from the sensor file
    rewind(temp_file); // Reset the file pointer to the beginning of the file
    if (fgets(temp_string, sizeof(temp_string), temp_file) == NULL) {
      perror("Error reading temperature from sensor file");
      return EXIT_FAILURE;
    }

    // Convert the temperature string to a float
    temperature = atof(temp_string) / 1000.0;

    // Check if the temperature is outside the allowed range
    if (temperature > MAX_TEMP || temperature < MIN_TEMP) {
      if (!alarm_flag) {
        printf("Temperature outside allowed range: %.2f Celsius\n", temperature);
        alarm_flag = 1; // Set the alarm flag
      }
    } else {
      alarm_flag = 0; // Reset the alarm flag
    }

    // Sleep for the specified interval
    sleep(TEMP_CHECK_INTERVAL);
  }

  // Close the temperature sensor file
  fclose(temp_file);

  return EXIT_SUCCESS;
}