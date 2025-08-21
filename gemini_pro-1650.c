//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of columns in a CSV row
#define MAX_COLUMNS 100

// Define the maximum length of a CSV row
#define MAX_ROW_LENGTH 1024

// Read a CSV file and print its contents to stdout
int main(int argc, char **argv) {
  // Check if the user has provided a filename
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the CSV file
  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    fprintf(stderr, "Error opening file %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  // Read the header row
  char header_row[MAX_ROW_LENGTH];
  if (fgets(header_row, MAX_ROW_LENGTH, fp) == NULL) {
    fprintf(stderr, "Error reading header row from file %s\n", argv[1]);
    fclose(fp);
    return EXIT_FAILURE;
  }

  // Print the header row
  printf("%s", header_row);

  // Read the data rows
  char row[MAX_ROW_LENGTH];
  while (fgets(row, MAX_ROW_LENGTH, fp) != NULL) {
    // Parse the row into columns
    char *columns[MAX_COLUMNS];
    int num_columns = 0;
    char *token = strtok(row, ",");
    while (token != NULL) {
      columns[num_columns++] = token;
      token = strtok(NULL, ",");
    }

    // Print the columns
    for (int i = 0; i < num_columns; i++) {
      printf("%s", columns[i]);
      if (i < num_columns - 1) {
        printf(",");
      }
    }

    printf("\n");
  }

  // Close the CSV file
  fclose(fp);

  return EXIT_SUCCESS;
}