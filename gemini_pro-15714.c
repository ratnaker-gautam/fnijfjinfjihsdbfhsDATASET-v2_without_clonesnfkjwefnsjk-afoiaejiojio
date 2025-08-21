//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// This is a macro to define the maximum number of columns in a CSV file.
#define MAX_COLUMNS 10

// This is a macro to define the maximum length of a line in a CSV file.
#define MAX_LINE_LENGTH 1024

// This is a struct to represent a CSV file.
typedef struct {
  char **data;
  int num_rows;
  int num_columns;
} csv_file;

// This function reads a CSV file into a struct.
csv_file *read_csv_file(char *filename) {
  // Open the CSV file.
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return NULL;
  }

  // Get the number of rows and columns in the CSV file.
  int num_rows = 0;
  int num_columns = 0;
  char line[MAX_LINE_LENGTH];
  while (fgets(line, MAX_LINE_LENGTH, fp)) {
    num_rows++;
    char *ptr = line;
    while (*ptr != '\n') {
      if (*ptr == ',') {
        num_columns++;
      }
      ptr++;
    }
  }

  // Rewind the file pointer to the beginning of the file.
  rewind(fp);

  // Allocate memory for the CSV file struct.
  csv_file *csv = malloc(sizeof(csv_file));
  if (csv == NULL) {
    return NULL;
  }

  // Allocate memory for the data array.
  csv->data = malloc(sizeof(char *) * num_rows);
  if (csv->data == NULL) {
    return NULL;
  }

  // Allocate memory for each row of the data array.
  for (int i = 0; i < num_rows; i++) {
    csv->data[i] = malloc(sizeof(char) * MAX_LINE_LENGTH);
    if (csv->data[i] == NULL) {
      return NULL;
    }
  }

  // Read the data from the CSV file into the data array.
  int row = 0;
  while (fgets(line, MAX_LINE_LENGTH, fp)) {
    strcpy(csv->data[row], line);
    row++;
  }

  // Close the CSV file.
  fclose(fp);

  // Set the number of rows and columns in the CSV file struct.
  csv->num_rows = num_rows;
  csv->num_columns = num_columns;

  // Return the CSV file struct.
  return csv;
}

// This function prints a CSV file to the console.
void print_csv_file(csv_file *csv) {
  // Print the data from the CSV file to the console.
  for (int i = 0; i < csv->num_rows; i++) {
    for (int j = 0; j < csv->num_columns; j++) {
      printf("%s", csv->data[i][j]);
      if (j < csv->num_columns - 1) {
        printf(",");
      }
    }
    printf("\n");
  }
}

// This function frees the memory allocated for a CSV file struct.
void free_csv_file(csv_file *csv) {
  // Free the memory allocated for the data array.
  for (int i = 0; i < csv->num_rows; i++) {
    free(csv->data[i]);
  }

  // Free the memory allocated for the CSV file struct.
  free(csv);
}

int main() {
  // Read a CSV file into a struct.
  csv_file *csv = read_csv_file("data.csv");
  if (csv == NULL) {
    return 1;
  }

  // Print the CSV file to the console.
  print_csv_file(csv);

  // Free the memory allocated for the CSV file struct.
  free_csv_file(csv);

  return 0;
}