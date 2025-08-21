//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000

typedef struct {
  char *name;
  int age;
} Person;

typedef struct {
  Person data[MAX_ROWS][MAX_COLS];
  int num_rows;
  int num_cols;
} Database;

void init_database(Database *db) {
  db->num_rows = 0;
  db->num_cols = 0;
}

int add_row(Database *db) {
  if (db->num_rows >= MAX_ROWS) {
    return -1;
  }
  db->num_rows++;
  return 0;
}

int add_col(Database *db) {
  if (db->num_cols >= MAX_COLS) {
    return -1;
  }
  db->num_cols++;
  return 0;
}

void set_cell(Database *db, int row, int col, char *name, int age) {
  if (row >= db->num_rows || col >= db->num_cols) {
    printf("Invalid position\n");
    return;
  }
  db->data[row][col].name = name;
  db->data[row][col].age = age;
}

void print_cell(Database *db, int row, int col) {
  if (row >= db->num_rows || col >= db->num_cols) {
    printf("Invalid position\n");
    return;
  }
  printf("Name: %s, Age: %d\n", db->data[row][col].name, db->data[row][col].age);
}

int main() {
  Database db;
  init_database(&db);

  add_row(&db);
  add_col(&db);

  set_cell(&db, 0, 0, "John", 25);
  set_cell(&db, 0, 1, "Doe", 30);

  print_cell(&db, 0, 0);
  print_cell(&db, 0, 1);

  return 0;
}