//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATABASE_SIZE 100
#define RECORD_SIZE 50

typedef struct record {
  char name[20];
  int age;
  char address[30];
} record_t;

typedef struct database {
  record_t records[DATABASE_SIZE];
  int capacity;
} database_t;

void init_database(database_t *db) {
  int i;

  for (i = 0; i < DATABASE_SIZE; i++) {
    db->records[i].name[0] = '\0';
    db->records[i].age = 0;
    db->records[i].address[0] = '\0';
  }

  db->capacity = DATABASE_SIZE;
}

void insert_record(database_t *db, char *name, int age, char *address) {
  int i;

  for (i = 0; i < DATABASE_SIZE; i++) {
    if (db->records[i].name[0] == '\0') {
      strcpy(db->records[i].name, name);
      db->records[i].age = age;
      strcpy(db->records[i].address, address);
      break;
    }
  }

  if (i == DATABASE_SIZE) {
    printf("Database is full, cannot insert more records!\n");
  }
}

void print_record(database_t *db, int index) {
  printf("Record %d: %s, %d, %s\n", index, db->records[index].name, db->records[index].age, db->records[index].address);
}

int search_record(database_t *db, char *name) {
  int i;

  for (i = 0; i < DATABASE_SIZE; i++) {
    if (strcmp(db->records[i].name, name) == 0) {
      return i;
    }
  }

  return -1;
}

int main() {
  database_t db;

  init_database(&db);

  insert_record(&db, "Alice", 25, "123 Main St");
  insert_record(&db, "Bob", 30, "456 Elm St");
  insert_record(&db, "Charlie", 35, "789 Oak St");

  print_record(&db, 0);
  print_record(&db, 1);
  print_record(&db, 2);

  int found = search_record(&db, "Alice");
  if (found != -1) {
    print_record(&db, found);
  } else {
    printf("Record not found\n");
  }

  return 0;
}