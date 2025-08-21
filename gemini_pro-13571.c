//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 1000

int main() {
  // Open the log file
  FILE *fp = fopen("log.txt", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return -1;
  }

  // Read the log file into an array of lines
  char lines[MAX_LINES][MAX_LINE_LENGTH];
  int num_lines = 0;
  while (fgets(lines[num_lines], MAX_LINE_LENGTH, fp) != NULL) {
    num_lines++;
  }
  fclose(fp);

  // Parse the log file and extract the data
  double data[num_lines];
  for (int i = 0; i < num_lines; i++) {
    char *line = lines[i];

    // Find the start of the data
    char *start = strstr(line, "data:");
    if (start == NULL) {
      continue;
    }

    // Extract the data
    char *end = strchr(start, '\n');
    if (end == NULL) {
      continue;
    }
    *end = '\0';

    // Convert the data to a double
    data[i] = atof(start + 5);
  }

  // Calculate the mean and standard deviation of the data
  double mean = 0;
  double sum_of_squares = 0;
  for (int i = 0; i < num_lines; i++) {
    mean += data[i];
    sum_of_squares += data[i] * data[i];
  }
  mean /= num_lines;
  double variance = sum_of_squares / num_lines - mean * mean;
  double stddev = sqrt(variance);

  // Print the results
  printf("Mean: %f\n", mean);
  printf("Standard deviation: %f\n", stddev);

  return 0;
}