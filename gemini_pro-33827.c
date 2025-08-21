//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum line length
#define MAX_LINE_LENGTH 1024

// Define the maximum number of fields in a log line
#define MAX_FIELDS 10

// Define the maximum length of a field
#define MAX_FIELD_LENGTH 100

// Define the field separator character
#define FIELD_SEPARATOR '\t'

// Define the log file name
#define LOG_FILE_NAME "log.txt"

// Main function
int main() {
  // Open the log file
  FILE *logFile = fopen(LOG_FILE_NAME, "r");
  if (logFile == NULL) {
    perror("Error opening log file");
    return EXIT_FAILURE;
  }

  // Read the first line of the log file
  char line[MAX_LINE_LENGTH];
  if (fgets(line, MAX_LINE_LENGTH, logFile) == NULL) {
    perror("Error reading log file");
    fclose(logFile);
    return EXIT_FAILURE;
  }

  // Parse the first line of the log file
  char *fields[MAX_FIELDS];
  int numFields = 0;
  char *field = strtok(line, FIELD_SEPARATOR);
  while (field != NULL) {
    fields[numFields] = field;
    numFields++;
    field = strtok(NULL, FIELD_SEPARATOR);
  }

  // Print the field names
  printf("Field Names:\n");
  for (int i = 0; i < numFields; i++) {
    printf("%s\t", fields[i]);
  }
  printf("\n");

  // Read the remaining lines of the log file
  while (fgets(line, MAX_LINE_LENGTH, logFile) != NULL) {
    // Parse the line
    field = strtok(line, FIELD_SEPARATOR);
    int index = 0;
    while (field != NULL) {
      // Trim the field
      int length = strlen(field);
      while (length > 0 && isspace(field[length - 1])) {
        length--;
      }
      field[length] = '\0';

      // Check if the field is empty
      if (length == 0) {
        field = strtok(NULL, FIELD_SEPARATOR);
        continue;
      }

      // Truncate the field if it is too long
      if (length > MAX_FIELD_LENGTH) {
        field[MAX_FIELD_LENGTH] = '\0';
      }

      // Store the field
      fields[index] = field;
      index++;

      // Get the next field
      field = strtok(NULL, FIELD_SEPARATOR);
    }

    // Print the fields
    printf("%s\t", fields[0]);
    printf("%s\t", fields[1]);
    printf("%s\n", fields[2]);
  }

  // Close the log file
  fclose(logFile);

  return EXIT_SUCCESS;
}