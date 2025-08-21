//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 100
#define RECORD_SIZE 50

typedef struct {
  char name[RECORD_SIZE];
  char email[RECORD_SIZE];
  int age;
} record_t;

typedef struct {
  record_t records[DATABASE_SIZE];
  int top;
} database_t;

void init_database(database_t *db) {
  int i;
  for (i = 0; i < DATABASE_SIZE; i++) {
    sprintf(db->records[i].name, "Person %d", i);
    sprintf(db->records[i].email, "person%d@example.com", i);
    db->records[i].age = i % 2 == 0 ? 25 : 35;
  }
  db->top = 0;
}

void add_record(database_t *db, char *name, char *email, int age) {
  int i;
  for (i = 0; i < DATABASE_SIZE; i++) {
    if (db->records[i].name[0] == '\0') {
      strcpy(db->records[i].name, name);
      strcpy(db->records[i].email, email);
      db->records[i].age = age;
      db->top = i + 1;
      break;
    }
  }
}

void print_records(database_t *db) {
  int i;
  for (i = 0; i < db->top; i++) {
    printf("%d. %s (%s, %d)\n", i, db->records[i].name, db->records[i].email, db->records[i].age);
  }
}

int main() {
  srand(time(NULL));
  database_t db;
  init_database(&db);

  char name[RECORD_SIZE];
  char email[RECORD_SIZE];
  int age;

  // Add some records
  add_record(&db, "Alice", "alice@example.com", 25);
  add_record(&db, "Bob", "bob@example.com", 35);
  add_record(&db, "Charlie", "charlie@example.com", 20);

  // Print the records
  print_records(&db);

  // Add some more records, but this time with a random age
  for (int i = 0; i < 5; i++) {
    sprintf(name, "Person %d", i);
    sprintf(email, "person%d@example.com", i);
    age = rand() % 2 == 0 ? 25 : 35;
    add_record(&db, name, email, age);
  }

  // Print the records again
  print_records(&db);

  return 0;
}