//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ASCII codes for special characters
#define QUOTE 34
#define COMMA 44

// Maximum number of fields in a CSV record
#define MAX_FIELDS 100

// Maximum length of a field in a CSV record
#define MAX_FIELD_LENGTH 1000

// Structure to store a CSV record
typedef struct {
  char *fields[MAX_FIELDS];
  int num_fields;
} CSVRecord;

// Function to read a CSV file and store the records in an array
CSVRecord *read_csv(const char *filename) {
  // Open the CSV file
  FILE *file = fopen(filename, "r");
  if (!file) {
    perror("Error opening CSV file");
    return NULL;
  }

  // Read the CSV file line by line
  char line[MAX_FIELD_LENGTH];
  int line_num = 0;
  CSVRecord *records = NULL;

  while (fgets(line, MAX_FIELD_LENGTH, file)) {
    // Allocate memory for a new CSV record
    CSVRecord *record = malloc(sizeof(CSVRecord));
    if (!record) {
      perror("Error allocating memory for CSV record");
      free_csv(records);
      fclose(file);
      return NULL;
    }

    // Initialize the CSV record
    record->num_fields = 0;

    // Parse the CSV line into fields
    char *field = strtok(line, ",");
    while (field) {
      // Remove leading and trailing whitespace from the field
      field = strtok(NULL, ",");
      if (!field) {
        break;
      }

      // Allocate memory for the field
      record->fields[record->num_fields] = malloc(strlen(field) + 1);
      if (!record->fields[record->num_fields]) {
        perror("Error allocating memory for CSV field");
        free_csv(records);
        fclose(file);
        return NULL;
      }

      // Copy the field into the CSV record
      strcpy(record->fields[record->num_fields], field);

      // Increment the number of fields in the CSV record
      record->num_fields++;
    }

    // Add the CSV record to the array of records
    records = realloc(records, (line_num + 1) * sizeof(CSVRecord));
    if (!records) {
      perror("Error reallocating memory for CSV records");
      free_csv(records);
      fclose(file);
      return NULL;
    }

    records[line_num] = *record;

    // Increment the line number
    line_num++;
  }

  // Close the CSV file
  fclose(file);

  return records;
}

// Function to free the memory allocated for a CSV record
void free_csv(CSVRecord *records) {
  if (!records) {
    return;
  }

  for (int i = 0; i < records->num_fields; i++) {
    free(records->fields[i]);
  }

  free(records);
}

// Function to print a CSV record
void print_csv(CSVRecord *record) {
  for (int i = 0; i < record->num_fields; i++) {
    printf("%s", record->fields[i]);
    if (i < record->num_fields - 1) {
      printf(",");
    }
  }

  printf("\n");
}

// Main function
int main() {
  // Read the CSV file
  CSVRecord *records = read_csv("example.csv");
  if (!records) {
    return EXIT_FAILURE;
  }

  // Print the CSV records
  for (int i = 0; i < records->num_fields; i++) {
    print_csv(records);
  }

  // Free the memory allocated for the CSV records
  free_csv(records);

  return EXIT_SUCCESS;
}