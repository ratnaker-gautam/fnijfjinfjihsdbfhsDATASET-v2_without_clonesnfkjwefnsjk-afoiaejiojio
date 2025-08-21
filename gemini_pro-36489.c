//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of columns in a CSV row
#define MAX_COLUMNS 10

// Define the maximum length of a CSV field
#define MAX_FIELD_LENGTH 100

// Define the delimiter character
#define DELIMITER ','

// Define the newline character
#define NEWLINE '\n'

// Read a CSV file and print its contents
int main(int argc, char *argv[]) {
  // Check if the user specified a CSV file
  if (argc != 2) {
    printf("Usage: %s <csv_file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the CSV file
  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("Error opening CSV file");
    return EXIT_FAILURE;
  }

  // Read the CSV file line by line
  char line[MAX_FIELD_LENGTH];
  while (fgets(line, sizeof(line), fp) != NULL) {
    // Split the line into fields
    char *fields[MAX_COLUMNS];
    int num_fields = 0;
    char *field = strtok(line, DELIMITER);
    while (field != NULL) {
      fields[num_fields++] = field;
      field = strtok(NULL, DELIMITER);
    }

    // Print the fields
    for (int i = 0; i < num_fields; i++) {
      printf("%s", fields[i]);
      if (i < num_fields - 1) {
        printf(",");
      }
    }

    // Print a newline
    printf("%c", NEWLINE);
  }

  // Close the CSV file
  fclose(fp);

  return EXIT_SUCCESS;
}