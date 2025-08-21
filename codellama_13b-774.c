//Code Llama-13B DATASET v1.0 Category: Table Game ; Style: grateful
// A unique C Table Game example program in a grateful style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5

// Struct to represent a table
typedef struct {
  int rows[NUM_ROWS][NUM_COLS];
} Table;

// Function to initialize a table with random values
void init_table(Table *table) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      table->rows[i][j] = rand() % 100;
    }
  }
}

// Function to print a table
void print_table(Table *table) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%d ", table->rows[i][j]);
    }
    printf("\n");
  }
}

// Function to add two tables
void add_tables(Table *table1, Table *table2, Table *result) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      result->rows[i][j] = table1->rows[i][j] + table2->rows[i][j];
    }
  }
}

// Function to subtract two tables
void sub_tables(Table *table1, Table *table2, Table *result) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      result->rows[i][j] = table1->rows[i][j] - table2->rows[i][j];
    }
  }
}

int main() {
  // Initialize two tables with random values
  Table table1, table2;
  init_table(&table1);
  init_table(&table2);

  // Print the two tables
  print_table(&table1);
  print_table(&table2);

  // Add the two tables
  Table result;
  add_tables(&table1, &table2, &result);

  // Print the sum of the two tables
  printf("The sum of the two tables is:\n");
  print_table(&result);

  // Subtract the two tables
  sub_tables(&table1, &table2, &result);

  // Print the difference of the two tables
  printf("The difference of the two tables is:\n");
  print_table(&result);

  return 0;
}