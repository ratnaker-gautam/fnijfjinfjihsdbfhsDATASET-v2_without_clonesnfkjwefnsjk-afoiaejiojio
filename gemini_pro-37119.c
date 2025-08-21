//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LINE_LENGTH 1024

// Function to parse a log line and extract the relevant fields
int parse_log_line(char *line, char **timestamp, char **level, char **message) {
  // Split the line into fields using the delimiter "|"
  char *fields[4];
  char *field = strtok(line, "|");
  int field_index = 0;
  while (field != NULL && field_index < 4) {
    fields[field_index++] = field;
    field = strtok(NULL, "|");
  }

  // Check if all four fields are present
  if (field_index != 4) {
    return -1;
  }

  // Assign the relevant fields to the output parameters
  *timestamp = fields[0];
  *level = fields[1];
  *message = fields[2];

  return 0;
}

// Function to calculate the mean of an array of numbers
double calculate_mean(double *numbers, int length) {
  double sum = 0;
  for (int i = 0; i < length; i++) {
    sum += numbers[i];
  }
  return sum / length;
}

// Function to calculate the standard deviation of an array of numbers
double calculate_standard_deviation(double *numbers, int length) {
  double mean = calculate_mean(numbers, length);
  double variance = 0;
  for (int i = 0; i < length; i++) {
    variance += pow(numbers[i] - mean, 2);
  }
  return sqrt(variance / length);
}

// Function to analyze the log file and print the results
void analyze_log_file(char *filename) {
  // Open the log file
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    perror("Error opening log file");
    exit(1);
  }

  // Read the log file line by line
  char line[MAX_LINE_LENGTH];
  char *timestamp, *level, *message;
  int error_count = 0;
  int warning_count = 0;
  int info_count = 0;
  double response_times[10000];
  int response_time_count = 0;
  while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
    // Parse the log line
    if (parse_log_line(line, &timestamp, &level, &message) == 0) {
      // Increment the count of errors, warnings, or info messages
      if (strcmp(level, "ERROR") == 0) {
        error_count++;
      } else if (strcmp(level, "WARNING") == 0) {
        warning_count++;
      } else if (strcmp(level, "INFO") == 0) {
        info_count++;
      }

      // Extract the response time from the message
      char *response_time_str = strstr(message, "Response time:");
      if (response_time_str != NULL) {
        // Convert the response time string to a double
        double response_time = atof(response_time_str + strlen("Response time:"));

        // Add the response time to the array
        response_times[response_time_count++] = response_time;
      }
    }
  }

  // Close the log file
  fclose(file);

  // Print the results
  printf("Error count: %d\n", error_count);
  printf("Warning count: %d\n", warning_count);
  printf("Info count: %d\n", info_count);
  printf("Mean response time: %.2f ms\n", calculate_mean(response_times, response_time_count));
  printf("Standard deviation of response time: %.2f ms\n", calculate_standard_deviation(response_times, response_time_count));
}

int main(int argc, char **argv) {
  // Check if the user has specified a log file
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <log file>\n", argv[0]);
    exit(1);
  }

  // Analyze the log file
  analyze_log_file(argv[1]);

  return 0;
}