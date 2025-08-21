//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: ephemeral
// Database Indexing System Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 256
#define MAX_DATA_SIZE 256

typedef struct {
  char key[MAX_KEY_SIZE];
  char data[MAX_DATA_SIZE];
} Record;

typedef struct {
  Record* records;
  int num_records;
} Database;

void init_database(Database* db) {
  db->records = NULL;
  db->num_records = 0;
}

void add_record(Database* db, char* key, char* data) {
  if (db->num_records == 0) {
    db->records = malloc(sizeof(Record));
    strcpy(db->records[0].key, key);
    strcpy(db->records[0].data, data);
    db->num_records++;
    return;
  }

  for (int i = 0; i < db->num_records; i++) {
    if (strcmp(db->records[i].key, key) == 0) {
      // key already exists, update the data
      strcpy(db->records[i].data, data);
      return;
    }
  }

  // key does not exist, add a new record
  db->records = realloc(db->records, (db->num_records + 1) * sizeof(Record));
  strcpy(db->records[db->num_records].key, key);
  strcpy(db->records[db->num_records].data, data);
  db->num_records++;
}

void get_record(Database* db, char* key, char* data) {
  for (int i = 0; i < db->num_records; i++) {
    if (strcmp(db->records[i].key, key) == 0) {
      strcpy(data, db->records[i].data);
      return;
    }
  }
}

void delete_record(Database* db, char* key) {
  for (int i = 0; i < db->num_records; i++) {
    if (strcmp(db->records[i].key, key) == 0) {
      // found the record, remove it from the array
      for (int j = i; j < db->num_records - 1; j++) {
        db->records[j] = db->records[j + 1];
      }
      db->num_records--;
      return;
    }
  }
}

int main() {
  Database db;
  init_database(&db);

  // add some records
  add_record(&db, "name", "John Doe");
  add_record(&db, "age", "30");
  add_record(&db, "email", "johndoe@example.com");

  // get a record
  char data[MAX_DATA_SIZE];
  get_record(&db, "age", data);
  printf("Age: %s\n", data);

  // delete a record
  delete_record(&db, "email");

  // add a new record
  add_record(&db, "email", "johndoe123@example.com");

  return 0;
}