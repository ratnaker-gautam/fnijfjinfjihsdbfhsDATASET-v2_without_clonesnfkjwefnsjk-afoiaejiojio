//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 10
#define MAX_COLS 10

typedef struct {
  int data;
  int row;
  int col;
} Cell;

typedef struct {
  Cell cells[MAX_ROWS][MAX_COLS];
  int num_rows;
  int num_cols;
} Table;

void print_table(Table *table) {
  for (int i = 0; i < table->num_rows; i++) {
    for (int j = 0; j < table->num_cols; j++) {
      printf("%d ", table->cells[i][j].data);
    }
    printf("\n");
  }
}

void insert_cell(Table *table, int data, int row, int col) {
  if (row < 0 || row >= table->num_rows || col < 0 || col >= table->num_cols) {
    return;
  }

  table->cells[row][col].data = data;
  table->cells[row][col].row = row;
  table->cells[row][col].col = col;
}

void delete_cell(Table *table, int row, int col) {
  if (row < 0 || row >= table->num_rows || col < 0 || col >= table->num_cols) {
    return;
  }

  table->cells[row][col].data = 0;
  table->cells[row][col].row = -1;
  table->cells[row][col].col = -1;
}

int main() {
  Table table;

  table.num_rows = MAX_ROWS;
  table.num_cols = MAX_COLS;

  for (int i = 0; i < table.num_rows; i++) {
    for (int j = 0; j < table.num_cols; j++) {
      table.cells[i][j].data = 0;
      table.cells[i][j].row = -1;
      table.cells[i][j].col = -1;
    }
  }

  insert_cell(&table, 1, 0, 0);
  insert_cell(&table, 2, 0, 1);
  insert_cell(&table, 3, 0, 2);
  insert_cell(&table, 4, 1, 0);
  insert_cell(&table, 5, 1, 1);
  insert_cell(&table, 6, 1, 2);
  insert_cell(&table, 7, 2, 0);
  insert_cell(&table, 8, 2, 1);
  insert_cell(&table, 9, 2, 2);

  print_table(&table);

  delete_cell(&table, 0, 1);
  delete_cell(&table, 1, 2);

  print_table(&table);

  return 0;
}