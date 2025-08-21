//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DB_SIZE 100
#define MAX_ROW_SIZE 100

typedef struct {
  char name[MAX_ROW_SIZE];
  char value[MAX_ROW_SIZE];
} DBRow;

typedef struct {
  DBRow rows[MAX_DB_SIZE];
  int size;
} Database;

Database db;

void db_init() {
  db.size = 0;
}

void db_add_row(char *name, char *value) {
  if (db.size == MAX_DB_SIZE) {
    printf("Database is full!\n");
    return;
  }

  strcpy(db.rows[db.size].name, name);
  strcpy(db.rows[db.size].value, value);

  db.size++;
}

void db_print_row(int row) {
  if (row >= db.size) {
    printf("Invalid row index!\n");
    return;
  }

  printf("%s: %s\n", db.rows[row].name, db.rows[row].value);
}

void db_print_all() {
  for (int i = 0; i < db.size; i++) {
    db_print_row(i);
  }
}

void db_delete_row(int row) {
  if (row >= db.size) {
    printf("Invalid row index!\n");
    return;
  }

  for (int i = row; i < db.size - 1; i++) {
    db.rows[i] = db.rows[i + 1];
  }

  db.size--;
}

int main() {
  db_init();

  db_add_row("name", "John Doe");
  db_add_row("age", "25");
  db_add_row("occupation", "Software Engineer");

  db_print_all();

  db_delete_row(1);

  printf("\nAfter deleting row 1:\n");
  db_print_all();

  return 0;
}