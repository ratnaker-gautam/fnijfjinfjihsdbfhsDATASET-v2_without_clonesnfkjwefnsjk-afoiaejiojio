//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 10
#define MAX_FIELD_SIZE 50

typedef struct {
  char name[MAX_FIELD_SIZE];
  char type[MAX_FIELD_SIZE];
  bool indexed;
} Field;

typedef struct {
  Field fields[MAX_FIELDS];
  int num_fields;
  int num_records;
  char records[MAX_RECORDS][MAX_FIELD_SIZE * MAX_FIELDS];
} Database;

Database database;

void create_database() {
  strcpy(database.fields[0].name, "id");
  strcpy(database.fields[0].type, "int");
  database.fields[0].indexed = true;

  strcpy(database.fields[1].name, "name");
  strcpy(database.fields[1].type, "string");
  database.fields[1].indexed = true;

  strcpy(database.fields[2].name, "age");
  strcpy(database.fields[2].type, "int");
  database.fields[2].indexed = false;

  database.num_fields = 3;
  database.num_records = 0;
}

void insert_record(char *record) {
  strcpy(database.records[database.num_records++], record);
}

void search_record(char *field, char *value) {
  for (int i = 0; i < database.num_records; i++) {
    char *record = database.records[i];
    char *field_value = strtok(record, ",");
    while (field_value != NULL) {
      if (strcmp(field, database.fields[0].name) == 0 && strcmp(field_value, value) == 0) {
        printf("Found record: %s\n", record);
        return;
      }
      field_value = strtok(NULL, ",");
    }
  }
  printf("Record not found\n");
}

int main() {
  create_database();
  insert_record("1,John Doe,25");
  insert_record("2,Jane Doe,30");
  insert_record("3,John Smith,27");
  insert_record("4,Jane Smith,28");

  search_record("id", "2");
  search_record("name", "John Smith");

  return 0;
}