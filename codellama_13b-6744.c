//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: peaceful
/*
 * Log Analysis Program
 *
 * Written in C
 *
 * Logs can be found in /var/log/
 *
 * Usage:
 *  ./log_analysis.c <log_file>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
  // Check for proper usage
  if (argc != 2) {
    printf("Usage: %s <log_file>\n", argv[0]);
    return 1;
  }

  // Open log file
  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    printf("Error opening log file: %s\n", argv[1]);
    return 1;
  }

  // Initialize variables
  char line[1024];
  int line_num = 0;
  int errors = 0;
  int warnings = 0;

  // Read log file line by line
  while (fgets(line, sizeof(line), fp) != NULL) {
    line_num++;

    // Check for errors
    if (strstr(line, "ERROR") != NULL) {
      errors++;
    }

    // Check for warnings
    if (strstr(line, "WARNING") != NULL) {
      warnings++;
    }
  }

  // Print summary
  printf("Log file: %s\n", argv[1]);
  printf("Number of lines: %d\n", line_num);
  printf("Errors: %d\n", errors);
  printf("Warnings: %d\n", warnings);

  // Close log file
  fclose(fp);

  return 0;
}