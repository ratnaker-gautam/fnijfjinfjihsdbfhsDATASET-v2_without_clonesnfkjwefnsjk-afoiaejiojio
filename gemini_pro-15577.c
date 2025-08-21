//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: Claude Shannon
// Define the header file for the CSV reader
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_LINE_SIZE 1024

// Define the CSV reader struct
typedef struct {
  FILE *file;
  char *line;
  int line_size;
  int line_num;
  int field_count;
  char **fields;
} CSVReader;

// Create a new CSV reader
CSVReader *csv_reader_new(FILE *file) {
  CSVReader *reader = malloc(sizeof(CSVReader));
  reader->file = file;
  reader->line = NULL;
  reader->line_size = 0;
  reader->line_num = 0;
  reader->field_count = 0;
  reader->fields = NULL;
  return reader;
}

// Free the CSV reader
void csv_reader_free(CSVReader *reader) {
  if (reader->line != NULL) {
    free(reader->line);
  }
  if (reader->fields != NULL) {
    for (int i = 0; i < reader->field_count; i++) {
      free(reader->fields[i]);
    }
    free(reader->fields);
  }
  free(reader);
}

// Read the next line from the CSV reader
int csv_reader_read_line(CSVReader *reader) {
  // Read the next line from the file
  char *line = fgets(reader->line, reader->line_size, reader->file);
  if (line == NULL) {
    return -1;
  }

  // Increment the line number
  reader->line_num++;

  // Parse the line into fields
  reader->field_count = 0;
  char *field = strtok(line, ",");
  while (field != NULL) {
    // Allocate memory for the field
    reader->fields = realloc(reader->fields, (reader->field_count + 1) * sizeof(char *));
    reader->fields[reader->field_count] = strdup(field);

    // Increment the field count
    reader->field_count++;

    // Get the next field
    field = strtok(NULL, ",");
  }

  // Return the number of fields
  return reader->field_count;
}

// Get the value of the specified field
char *csv_reader_get_field(CSVReader *reader, int index) {
  if (index < 0 || index >= reader->field_count) {
    return NULL;
  }

  // Return the value of the field
  return reader->fields[index];
}

// Print the CSV reader
void csv_reader_print(CSVReader *reader) {
  // Print the header
  printf("CSV Reader\n");
  printf("File: %s\n", reader->file);
  printf("Line number: %d\n", reader->line_num);
  printf("Field count: %d\n", reader->field_count);

  // Print the fields
  for (int i = 0; i < reader->field_count; i++) {
    printf("Field %d: %s\n", i + 1, reader->fields[i]);
  }
}

// Main function
int main() {
  // Open the CSV file
  FILE *file = fopen("data.csv", "r");
  if (file == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  // Create the CSV reader
  CSVReader *reader = csv_reader_new(file);

  // Read the CSV file
  int line_count = 0;
  while (csv_reader_read_line(reader) != -1) {
    // Print the CSV reader
    csv_reader_print(reader);

    // Increment the line count
    line_count++;
  }

  // Close the CSV file
  fclose(file);

  // Free the CSV reader
  csv_reader_free(reader);

  // Return success
  return EXIT_SUCCESS;
}