//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rows and columns in the database
#define MAX_ROWS 100
#define MAX_COLS 10

// Define the data types that can be stored in the database
typedef enum {
  INT,
  FLOAT,
  STRING
} data_type;

// Define the structure of a database table
typedef struct {
  char *name;
  data_type type;
  void *data;
} table_column;

// Define the structure of a database row
typedef struct {
  table_column *columns;
  int num_columns;
} table_row;

// Define the structure of a database table
typedef struct {
  char *name;
  table_row *rows;
  int num_rows;
  int num_cols;
} table;

// Create a new database table
table *create_table(char *name, int num_cols) {
  table *table = malloc(sizeof(table));
  table->name = name;
  table->num_cols = num_cols;
  table->rows = malloc(sizeof(table_row) * MAX_ROWS);
  table->num_rows = 0;
  return table;
}

// Add a new row to a database table
void add_row(table *table, table_row *row) {
  table->rows[table->num_rows] = *row;
  table->num_rows++;
}

// Get a row from a database table
table_row *get_row(table *table, int row_index) {
  return &table->rows[row_index];
}

// Get a column from a database table row
void *get_column(table_row *row, int col_index) {
  return row->columns[col_index].data;
}

// Print a database table
void print_table(table *table) {
  printf("Table: %s\n", table->name);
  for (int i = 0; i < table->num_rows; i++) {
    table_row *row = get_row(table, i);
    for (int j = 0; j < table->num_cols; j++) {
      void *data = get_column(row, j);
      switch (row->columns[j].type) {
        case INT:
          printf("%d ", *(int *)data);
          break;
        case FLOAT:
          printf("%f ", *(float *)data);
          break;
        case STRING:
          printf("%s ", (char *)data);
          break;
      }
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Create a new database table
  table *table = create_table("students", 3);

  // Add some rows to the table
  table_row row1 = {
    .columns = malloc(sizeof(table_column) * 3),
    .num_columns = 3
  };
  row1.columns[0].name = "id";
  row1.columns[0].type = INT;
  row1.columns[0].data = malloc(sizeof(int));
  *(int *)row1.columns[0].data = 1;
  row1.columns[1].name = "name";
  row1.columns[1].type = STRING;
  row1.columns[1].data = malloc(sizeof(char) * 20);
  strcpy(row1.columns[1].data, "John Doe");
  row1.columns[2].name = "gpa";
  row1.columns[2].type = FLOAT;
  row1.columns[2].data = malloc(sizeof(float));
  *(float *)row1.columns[2].data = 3.5;
  add_row(table, &row1);

  table_row row2 = {
    .columns = malloc(sizeof(table_column) * 3),
    .num_columns = 3
  };
  row2.columns[0].name = "id";
  row2.columns[0].type = INT;
  row2.columns[0].data = malloc(sizeof(int));
  *(int *)row2.columns[0].data = 2;
  row2.columns[1].name = "name";
  row2.columns[1].type = STRING;
  row2.columns[1].data = malloc(sizeof(char) * 20);
  strcpy(row2.columns[1].data, "Jane Doe");
  row2.columns[2].name = "gpa";
  row2.columns[2].type = FLOAT;
  row2.columns[2].data = malloc(sizeof(float));
  *(float *)row2.columns[2].data = 3.7;
  add_row(table, &row2);

  // Print the table
  print_table(table);

  return 0;
}