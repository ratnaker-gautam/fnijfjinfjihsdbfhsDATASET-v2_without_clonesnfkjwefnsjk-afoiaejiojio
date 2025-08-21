//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Define the CSV file path
  char *filepath = "data.csv";

  // Open the CSV file
  FILE *fp = fopen(filepath, "r");
  if (fp == NULL) {
    perror("Error opening file");
    return -1;
  }

  // Read the header line
  char line[1024];
  fgets(line, 1024, fp);

  // Split the header line into columns
  char *columns[10];
  int num_columns = 0;
  char *token = strtok(line, ",");
  while (token != NULL) {
    columns[num_columns++] = token;
    token = strtok(NULL, ",");
  }

  // Read the data lines
  int num_rows = 0;
  while (fgets(line, 1024, fp)) {
    // Split the data line into columns
    char *values[10];
    int num_values = 0;
    token = strtok(line, ",");
    while (token != NULL) {
      values[num_values++] = token;
      token = strtok(NULL, ",");
    }

    // Print the data columns
    for (int i = 0; i < num_values; i++) {
      printf("%s,", values[i]);
    }
    printf("\n");

    num_rows++;
  }

  // Close the CSV file
  fclose(fp);

  return 0;
}