//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: relaxed
// database_indexing_system.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000

typedef struct {
  char key[MAX_KEY_SIZE];
  char value[MAX_VALUE_SIZE];
} Record;

typedef struct {
  Record records[100];
  int num_records;
} Database;

void init_database(Database *db) {
  db->num_records = 0;
}

void add_record(Database *db, const char *key, const char *value) {
  if (db->num_records >= 100) {
    printf("Database is full.\n");
    return;
  }

  strcpy(db->records[db->num_records].key, key);
  strcpy(db->records[db->num_records].value, value);
  db->num_records++;
}

void print_record(const Record *record) {
  printf("%s: %s\n", record->key, record->value);
}

void print_all_records(const Database *db) {
  for (int i = 0; i < db->num_records; i++) {
    print_record(&db->records[i]);
  }
}

int main() {
  Database db;
  init_database(&db);

  add_record(&db, "name", "John");
  add_record(&db, "age", "25");
  add_record(&db, "city", "New York");

  print_all_records(&db);

  return 0;
}