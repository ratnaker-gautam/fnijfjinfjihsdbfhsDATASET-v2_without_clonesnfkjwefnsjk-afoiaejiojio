//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a line in the CSV file
#define MAX_LINE_SIZE 1024

// Define the maximum number of fields in a line
#define MAX_FIELDS 10

// Define the maximum size of a field
#define MAX_FIELD_SIZE 1024

// Define the delimiter used to separate fields in the CSV file
#define DELIMITER ','

// Define the newline character used to separate lines in the CSV file
#define NEWLINE '\n'

// Define the error code for invalid input
#define INVALID_INPUT -1

// Define the error code for end of file
#define END_OF_FILE -2

// Define the error code for memory allocation error
#define MEMORY_ALLOCATION_ERROR -3

// Define the type of a CSV reader
typedef struct csv_reader {
  FILE *file;  // The file to read from
  char line[MAX_LINE_SIZE];  // The current line being read
  int num_fields;  // The number of fields in the current line
  char *fields[MAX_FIELDS];  // The fields in the current line
} csv_reader;

// Create a new CSV reader
csv_reader *csv_reader_new(FILE *file) {
  csv_reader *reader = malloc(sizeof(csv_reader));
  if (reader == NULL) {
    return NULL;
  }

  reader->file = file;
  reader->num_fields = 0;

  return reader;
}

// Free a CSV reader
void csv_reader_free(csv_reader *reader) {
  if (reader != NULL) {
    free(reader);
  }
}

// Read the next line from a CSV file
int csv_reader_read_line(csv_reader *reader) {
  // Read a line from the file
  if (fgets(reader->line, MAX_LINE_SIZE, reader->file) == NULL) {
    return END_OF_FILE;
  }

  // Parse the line into fields
  reader->num_fields = 0;
  char *field = strtok(reader->line, DELIMITER);
  while (field != NULL) {
    if (reader->num_fields >= MAX_FIELDS) {
      return INVALID_INPUT;
    }

    reader->fields[reader->num_fields] = field;
    reader->num_fields++;

    field = strtok(NULL, DELIMITER);
  }

  // Return the number of fields in the line
  return reader->num_fields;
}

// Get the value of a field in the current line
char *csv_reader_get_field(csv_reader *reader, int index) {
  if (index < 0 || index >= reader->num_fields) {
    return NULL;
  }

  return reader->fields[index];
}

// Print the current line to the console
void csv_reader_print_line(csv_reader *reader) {
  for (int i = 0; i < reader->num_fields; i++) {
    printf("%s", reader->fields[i]);
    if (i < reader->num_fields - 1) {
      printf(",");
    }
  }
  printf("\n");
}

// Read and print all the lines in a CSV file
int csv_reader_read_all_lines(csv_reader *reader) {
  int line_number = 0;
  int num_lines = 0;

  while (1) {
    int num_fields = csv_reader_read_line(reader);
    if (num_fields == END_OF_FILE) {
      break;
    } else if (num_fields == INVALID_INPUT) {
      return INVALID_INPUT;
    }

    line_number++;
    num_lines++;

    csv_reader_print_line(reader);
  }

  return num_lines;
}

// Main function
int main() {
  // Open the CSV file
  FILE *file = fopen("data.csv", "r");
  if (file == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  // Create a CSV reader
  csv_reader *reader = csv_reader_new(file);
  if (reader == NULL) {
    perror("Error creating CSV reader");
    fclose(file);
    return EXIT_FAILURE;
  }

  // Read and print all the lines in the CSV file
  int num_lines = csv_reader_read_all_lines(reader);
  if (num_lines == INVALID_INPUT) {
    perror("Error reading CSV file");
    csv_reader_free(reader);
    fclose(file);
    return EXIT_FAILURE;
  }

  // Close the CSV file
  fclose(file);

  // Free the CSV reader
  csv_reader_free(reader);

  // Return success
  return EXIT_SUCCESS;
}