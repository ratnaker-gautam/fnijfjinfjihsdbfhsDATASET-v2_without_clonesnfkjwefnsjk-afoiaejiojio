//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLUMNS 100
#define MAX_ROWS 1000

char *csv_data[MAX_ROWS][MAX_COLUMNS];
int num_rows = 0;
int num_columns = 0;

int main() {
  // Open the CSV file
  FILE *csv_file = fopen("data.csv", "r");
  if (csv_file == NULL) {
    perror("Error opening CSV file");
    return EXIT_FAILURE;
  }

  // Read the CSV file line by line
  char line[1024];
  while (fgets(line, sizeof(line), csv_file)) {
    // Split the line into columns
    char *columns[MAX_COLUMNS];
    int num_columns = 0;
    char *column = strtok(line, ",");
    while (column != NULL) {
      columns[num_columns++] = column;
      column = strtok(NULL, ",");
    }

    // Add the columns to the CSV data array
    for (int i = 0; i < num_columns; i++) {
      csv_data[num_rows][i] = columns[i];
    }

    // Increment the number of rows
    num_rows++;
  }

  // Close the CSV file
  fclose(csv_file);

  // Print the CSV data
  for (int i = 0; i < num_rows; i++) {
    for (int j = 0; j < num_columns; j++) {
      printf("%s ", csv_data[i][j]);
    }
    printf("\n");
  }

  return EXIT_SUCCESS;
}