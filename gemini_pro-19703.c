//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Defines the maximum length of a line in the CSV file
#define MAX_LINE_LENGTH 1024

// Defines the maximum number of fields in a line in the CSV file
#define MAX_NUM_FIELDS 10

// Defines the delimiter used to separate fields in the CSV file
#define DELIMITER ','

// Defines the number of rows in the CSV file
#define NUM_ROWS 5

// Defines the number of columns in the CSV file
#define NUM_COLUMNS 3

// Defines the CSV file name
#define CSV_FILE_NAME "sales.csv"

// Defines the structure of a row in the CSV file
typedef struct {
  char *fields[MAX_NUM_FIELDS];
} row_t;

// Defines the structure of the CSV file
typedef struct {
  row_t rows[NUM_ROWS];
  int num_rows;
} csv_t;

// Reads a line from the CSV file and stores it in the given row
int read_line(FILE *fp, row_t *row) {
  char line[MAX_LINE_LENGTH];

  // Read a line from the file
  if (fgets(line, MAX_LINE_LENGTH, fp) == NULL) {
    return -1;
  }

  // Tokenize the line into fields
  char *token = strtok(line, DELIMITER);
  int field_index = 0;
  while (token != NULL) {
    row->fields[field_index] = token;
    token = strtok(NULL, DELIMITER);
    field_index++;
  }

  return 0;
}

// Reads the CSV file and stores it in the given CSV structure
int read_csv(const char *filename, csv_t *csv) {
  FILE *fp;

  // Open the file
  fp = fopen(filename, "r");
  if (fp == NULL) {
    return -1;
  }

  // Read the lines from the file
  int row_index = 0;
  while (read_line(fp, &csv->rows[row_index]) == 0) {
    row_index++;
  }

  // Close the file
  fclose(fp);

  // Set the number of rows in the CSV structure
  csv->num_rows = row_index;

  return 0;
}

// Prints the CSV file to the console
void print_csv(csv_t *csv) {
  for (int i = 0; i < csv->num_rows; i++) {
    for (int j = 0; j < NUM_COLUMNS; j++) {
      printf("%s,", csv->rows[i].fields[j]);
    }
    printf("\n");
  }
}

// Sorts the CSV file by the given column
void sort_csv(csv_t *csv, int column) {
  // Sort the rows using a bubble sort algorithm
  for (int i = 0; i < csv->num_rows - 1; i++) {
    for (int j = 0; j < csv->num_rows - i - 1; j++) {
      if (strcmp(csv->rows[j].fields[column], csv->rows[j + 1].fields[column]) > 0) {
        row_t temp = csv->rows[j];
        csv->rows[j] = csv->rows[j + 1];
        csv->rows[j + 1] = temp;
      }
    }
  }
}

// Filters the CSV file by the given value
void filter_csv(csv_t *csv, int column, const char *value) {
  int new_num_rows = 0;

  // Count the number of rows that match the value
  for (int i = 0; i < csv->num_rows; i++) {
    if (strcmp(csv->rows[i].fields[column], value) == 0) {
      new_num_rows++;
    }
  }

  // Create a new CSV structure with the filtered rows
  csv_t filtered_csv;
  filtered_csv.num_rows = new_num_rows;

  int filtered_row_index = 0;
  for (int i = 0; i < csv->num_rows; i++) {
    if (strcmp(csv->rows[i].fields[column], value) == 0) {
      filtered_csv.rows[filtered_row_index] = csv->rows[i];
      filtered_row_index++;
    }
  }

  // Replace the original CSV structure with the filtered CSV structure
  *csv = filtered_csv;
}

// Generates a sales report from the CSV file
void generate_sales_report(csv_t *csv) {
  // Calculate the total sales for each product
  double total_sales[NUM_COLUMNS];
  for (int i = 0; i < NUM_COLUMNS; i++) {
    total_sales[i] = 0.0;
  }
  for (int i = 0; i < csv->num_rows; i++) {
    for (int j = 0; j < NUM_COLUMNS; j++) {
      total_sales[j] += atof(csv->rows[i].fields[j]);
    }
  }

  // Print the sales report
  printf("Sales Report\n");
  printf("-------------------------------------------------\n");
  for (int i = 0; i < NUM_COLUMNS; i++) {
    printf("%s: $%.2f\n", csv->rows[0].fields[i], total_sales[i]);
  }
  printf("-------------------------------------------------\n");
}

// Main function
int main(void) {
  // Read the CSV file
  csv_t csv;
  if (read_csv(CSV_FILE_NAME, &csv) != 0) {
    printf("Error reading CSV file.\n");
    return 1;
  }

  // Print the original CSV file
  printf("Original CSV File:\n");
  print_csv(&csv);
  printf("\n");

  // Sort the CSV file by the second column
  sort_csv(&csv, 1);

  // Print the sorted CSV file
  printf("Sorted CSV File:\n");
  print_csv(&csv);
  printf("\n");

  // Filter the CSV file by the value "Apple" in the first column
  filter_csv(&csv, 0, "Apple");

  // Print the filtered CSV file
  printf("Filtered CSV File:\n");
  print_csv(&csv);
  printf("\n");

  // Generate a sales report from the CSV file
  generate_sales_report(&csv);

  return 0;
}