//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of columns in a CSV row
#define MAX_COLUMNS 100

// Define the maximum length of a CSV row
#define MAX_ROW_LENGTH 1024

// Create a CSV reader struct
typedef struct csv_reader {
  FILE *fp;
  char *row;
  char **columns;
  int num_columns;
  int current_column;
} csv_reader;

// Create a new CSV reader
csv_reader *csv_reader_new(FILE *fp) {
  csv_reader *reader = malloc(sizeof(csv_reader));
  reader->fp = fp;
  reader->row = NULL;
  reader->columns = NULL;
  reader->num_columns = 0;
  reader->current_column = 0;
  return reader;
}

// Free a CSV reader
void csv_reader_free(csv_reader *reader) {
  if (reader->row) {
    free(reader->row);
  }
  if (reader->columns) {
    for (int i = 0; i < reader->num_columns; i++) {
      free(reader->columns[i]);
    }
    free(reader->columns);
  }
  free(reader);
}

// Read the next row from a CSV file
int csv_reader_next_row(csv_reader *reader) {
  // Read the next line from the file
  char *line = fgets(reader->row, MAX_ROW_LENGTH, reader->fp);
  if (line == NULL) {
    return 0;
  }

  // Split the line into columns
  reader->columns = malloc(sizeof(char *) * MAX_COLUMNS);
  reader->num_columns = 0;
  char *column = strtok(line, ",");
  while (column) {
    reader->columns[reader->num_columns] = strdup(column);
    reader->num_columns++;
    column = strtok(NULL, ",");
  }

  // Reset the current column index
  reader->current_column = 0;

  return 1;
}

// Get the next column from the current row
char *csv_reader_next_column(csv_reader *reader) {
  if (reader->current_column >= reader->num_columns) {
    return NULL;
  }

  return reader->columns[reader->current_column++];
}

// Get the value of a specific column from the current row
char *csv_reader_get_column(csv_reader *reader, int column_index) {
  if (column_index < 0 || column_index >= reader->num_columns) {
    return NULL;
  }

  return reader->columns[column_index];
}

// Print the current row to the console
void csv_reader_print_row(csv_reader *reader) {
  for (int i = 0; i < reader->num_columns; i++) {
    printf("%s", reader->columns[i]);
    if (i < reader->num_columns - 1) {
      printf(",");
    }
  }
  printf("\n");
}

int main() {
  // Open a CSV file
  FILE *fp = fopen("data.csv", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  // Create a CSV reader
  csv_reader *reader = csv_reader_new(fp);

  // Read the rows from the CSV file
  while (csv_reader_next_row(reader)) {
    // Print the row to the console
    csv_reader_print_row(reader);
  }

  // Free the CSV reader
  csv_reader_free(reader);

  // Close the CSV file
  fclose(fp);

  return EXIT_SUCCESS;
}