//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: realistic
/*
 * A simple CSV reader program in C
 *
 * This program reads a CSV file and prints the contents of each row to the console.
 * The program assumes that the CSV file is well-formed, with each row containing the
 * same number of fields.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum number of fields in a CSV row
#define MAX_FIELDS 10

// Maximum length of a field in a CSV row
#define MAX_FIELD_LENGTH 100

// Read a line from a file
//
// Args:
//   file: The file to read from
//   line: A pointer to the buffer to store the line in
//   max_line_length: The maximum length of the line
//
// Returns:
//   The number of characters read, or -1 on error
int read_line(FILE *file, char *line, int max_line_length) {
  int c;
  int i = 0;

  while ((c = fgetc(file)) != EOF && c != '\n' && i < max_line_length - 1) {
    line[i++] = c;
  }

  line[i] = '\0';

  return i;
}

// Split a line into fields
//
// Args:
//   line: The line to split
//   fields: A pointer to the array to store the fields in
//   max_fields: The maximum number of fields to store
//
// Returns:
//   The number of fields in the line, or -1 on error
int split_line(char *line, char *fields[MAX_FIELDS], int max_fields) {
  int i = 0;
  char *field;

  while ((field = strtok(line, ",")) != NULL && i < max_fields) {
    fields[i++] = field;
    line = NULL;
  }

  return i;
}

// Read a CSV file and print the contents of each row to the console
//
// Args:
//   filename: The name of the CSV file to read
int read_csv_file(char *filename) {
  FILE *file;
  char line[MAX_FIELD_LENGTH];
  char *fields[MAX_FIELDS];
  int num_fields;
  int i;

  // Open the CSV file
  file = fopen(filename, "r");
  if (file == NULL) {
    perror("Error opening file");
    return -1;
  }

  // Read each line from the CSV file
  while (read_line(file, line, MAX_FIELD_LENGTH) > 0) {
    // Split the line into fields
num_fields = split_line(line, fields, MAX_FIELDS);
    if (num_fields < 0) {
      perror("Error splitting line");
      fclose(file);
      return -1;
    }

    // Print the fields to the console
    for (i = 0; i < num_fields; i++) {
      printf("%s ", fields[i]);
    }
    printf("\n");
  }

  // Close the CSV file
  fclose(file);

  return 0;
}

// Main function
int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return -1;
  }

  // Read the CSV file
  if (read_csv_file(argv[1]) != 0) {
    return -1;
  }

  return 0;
}