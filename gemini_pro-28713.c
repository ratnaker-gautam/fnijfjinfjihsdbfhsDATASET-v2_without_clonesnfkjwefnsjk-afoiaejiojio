//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100000
#define MAX_RECORD_SIZE 1000

typedef struct {
  char data[MAX_RECORD_SIZE];
  int index;
} Record;

typedef struct {
  int num_records;
  Record records[MAX_RECORDS];
} Database;

// Create a new database with a given number of records.
Database *create_database(int num_records) {
  Database *db = malloc(sizeof(Database));
  if (db == NULL) {
    return NULL;
  }

  db->num_records = num_records;

  for (int i = 0; i < num_records; i++) {
    memset(db->records[i].data, 0, MAX_RECORD_SIZE);
    db->records[i].index = i;
  }

  return db;
}

// Destroy a database.
void destroy_database(Database *db) {
  if (db == NULL) {
    return;
  }

  free(db);
}

// Insert a record into a database.
int insert_record(Database *db, const char *data) {
  if (db == NULL || data == NULL) {
    return -1;
  }

  if (db->num_records >= MAX_RECORDS) {
    return -1;
  }

  strcpy(db->records[db->num_records].data, data);
  db->records[db->num_records].index = db->num_records;

  db->num_records++;

  return 0;
}

// Delete a record from a database.
int delete_record(Database *db, int index) {
  if (db == NULL || index < 0 || index >= db->num_records) {
    return -1;
  }

  for (int i = index + 1; i < db->num_records; i++) {
    db->records[i - 1] = db->records[i];
  }

  db->num_records--;

  return 0;
}

// Search for a record in a database.
int search_record(Database *db, const char *data) {
  if (db == NULL || data == NULL) {
    return -1;
  }

  for (int i = 0; i < db->num_records; i++) {
    if (strcmp(db->records[i].data, data) == 0) {
      return db->records[i].index;
    }
  }

  return -1;
}

// Print the contents of a database.
void print_database(Database *db) {
  if (db == NULL) {
    return;
  }

  printf("Database:\n");
  for (int i = 0; i < db->num_records; i++) {
    printf("%d: %s\n", db->records[i].index, db->records[i].data);
  }
}

int main() {
  // Create a new database.
  Database *db = create_database(10);

  // Insert some records into the database.
  insert_record(db, "Hello, world!");
  insert_record(db, "This is a test.");
  insert_record(db, "I am a paranoid programmer.");

  // Search for a record in the database.
  int index = search_record(db, "Hello, world!");

  // Delete the record from the database.
  delete_record(db, index);

  // Print the contents of the database.
  print_database(db);

  // Destroy the database.
  destroy_database(db);

  return 0;
}