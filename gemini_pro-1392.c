//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of columns in a CSV file.
#define MAX_COLUMNS 10

// Define the maximum length of a line in a CSV file.
#define MAX_LINE_LENGTH 1024

// Define the delimiter used to separate columns in a CSV file.
#define DELIMITER ','

// Read a CSV file and print its contents to the console.
int main(int argc, char **argv) {
  // Check if the user has provided a CSV file name.
  if (argc != 2) {
    printf("Usage: %s <csv_file_name>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the CSV file for reading.
  FILE *file = fopen(argv[1], "r");

  // Check if the file was opened successfully.
  if (file == NULL) {
    printf("Error opening file %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  // Read the first line of the CSV file to get the number of columns.
  char line[MAX_LINE_LENGTH];
  fgets(line, MAX_LINE_LENGTH, file);
  int num_columns = 0;
  char *column;
  while ((column = strtok(line, DELIMITER)) != NULL) {
    num_columns++;
  }

  // Check if the number of columns is valid.
  if (num_columns > MAX_COLUMNS) {
    printf("Error: too many columns in CSV file\n");
    return EXIT_FAILURE;
  }

  // Read the remaining lines of the CSV file and print their contents to the console.
  int i, j;
  while (fgets(line, MAX_LINE_LENGTH, file)) {
    // Reset the column counter.
    j = 0;
    // Parse the line into columns.
    column = strtok(line, DELIMITER);
    while (column != NULL) {
      // Print the column value.
      printf("%s", column);
      // Move to the next column.
      j++;
      column = strtok(NULL, DELIMITER);
    }
    // Print a newline character to separate the rows.
    printf("\n");
  }

  // Close the CSV file.
  fclose(file);

  return EXIT_SUCCESS;
}