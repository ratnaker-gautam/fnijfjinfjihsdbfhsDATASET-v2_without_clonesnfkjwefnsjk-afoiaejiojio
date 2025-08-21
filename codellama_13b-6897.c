//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: immersive
/*
 * Immersive C Log Analysis Program
 *
 * This program analyzes a log file and provides a detailed report of the
 * number of logs, the number of successful logs, and the number of
 * failed logs.
 *
 * Usage: log-analyzer <log-file>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LEN 1024
#define MAX_LINE_LEN 128

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: log-analyzer <log-file>\n");
    return 1;
  }

  // Open the log file
  FILE *log_file = fopen(argv[1], "r");
  if (log_file == NULL) {
    printf("Error opening log file\n");
    return 1;
  }

  // Initialize counters
  int total_logs = 0;
  int successful_logs = 0;
  int failed_logs = 0;

  // Read the log file line by line
  char line[MAX_LINE_LEN];
  while (fgets(line, MAX_LINE_LEN, log_file) != NULL) {
    // Ignore empty lines
    if (strlen(line) == 0) {
      continue;
    }

    // Ignore lines that are not logs
    if (strncmp(line, "Log: ", 5) != 0) {
      continue;
    }

    // Increment the total log counter
    total_logs++;

    // Check if the log is successful
    if (strstr(line, "success") != NULL) {
      successful_logs++;
    } else {
      failed_logs++;
    }
  }

  // Print the report
  printf("Total logs: %d\n", total_logs);
  printf("Successful logs: %d\n", successful_logs);
  printf("Failed logs: %d\n", failed_logs);

  // Close the log file
  fclose(log_file);

  return 0;
}