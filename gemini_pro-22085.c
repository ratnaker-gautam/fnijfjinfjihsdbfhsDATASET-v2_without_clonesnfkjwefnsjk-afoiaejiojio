//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Define the number of CPU cores
#define NUM_CORES 8

// Define the refresh interval (in seconds)
#define REFRESH_INTERVAL 1

// Define the CPU usage threshold (in percentage)
#define CPU_USAGE_THRESHOLD 80

// Declare the CPU usage array
float cpu_usage[NUM_CORES];

// Declare the main function
int main(void) {
  // Initialize the CPU usage array
  for (int i = 0; i < NUM_CORES; i++) {
    cpu_usage[i] = 0.0;
  }

  // Get the current time
  time_t start_time = time(NULL);

  // Loop forever
  while (1) {
    // Get the current time
    time_t current_time = time(NULL);

    // Calculate the elapsed time
    double elapsed_time = difftime(current_time, start_time);

    // If the refresh interval has passed, update the CPU usage array
    if (elapsed_time >= REFRESH_INTERVAL) {
      // Get the CPU usage for each core
      for (int i = 0; i < NUM_CORES; i++) {
        // Open the /proc/stat file
        FILE *stat_file = fopen("/proc/stat", "r");

        // Find the line for the ith core
        char line[1024];
        while (fgets(line, sizeof(line), stat_file) != NULL) {
          if (strncmp(line, "cpu", 3) == 0 && line[3] == '0' + i) {
            // Parse the CPU usage from the line
            char *ptr = line;
            for (int j = 0; j < 41; j++) {
              ptr = strchr(ptr, ' ');
              if (ptr == NULL) {
                break;
              }
              ptr++;
            }
            cpu_usage[i] = 100.0 * (1.0 - atof(ptr) / (atof(ptr) + atof(ptr + 1)));

            // Break out of the loop
            break;
          }
        }

        // Close the /proc/stat file
        fclose(stat_file);
      }

      // Reset the start time
      start_time = current_time;
    }

    // Check if the CPU usage threshold has been exceeded
    int num_cores_over_threshold = 0;
    for (int i = 0; i < NUM_CORES; i++) {
      if (cpu_usage[i] > CPU_USAGE_THRESHOLD) {
        num_cores_over_threshold++;
      }
    }

    // If the CPU usage threshold has been exceeded, print a warning message
    if (num_cores_over_threshold > 0) {
      printf("Warning: CPU usage threshold exceeded on %d cores\n", num_cores_over_threshold);
    }

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}