//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the maximum length of a record
#define MAX_RECORD_LENGTH 100

// Define the structure of a record
typedef struct {
  int id;
  char name[MAX_RECORD_LENGTH];
  char address[MAX_RECORD_LENGTH];
  char phone[MAX_RECORD_LENGTH];
} Record;

// Define the structure of the database
typedef struct {
  Record records[MAX_RECORDS];
  int num_records;
} Database;

// Create a new database
Database* create_database() {
  Database* db = malloc(sizeof(Database));
  db->num_records = 0;
  return db;
}

// Add a new record to the database
void add_record(Database* db, Record* record) {
  db->records[db->num_records] = *record;
  db->num_records++;
}

// Print the database
void print_database(Database* db) {
  for (int i = 0; i < db->num_records; i++) {
    printf("Record %d:\n", i + 1);
    printf("  ID: %d\n", db->records[i].id);
    printf("  Name: %s\n", db->records[i].name);
    printf("  Address: %s\n", db->records[i].address);
    printf("  Phone: %s\n", db->records[i].phone);
  }
}

// Search the database for a record by ID
Record* search_record_by_id(Database* db, int id) {
  for (int i = 0; i < db->num_records; i++) {
    if (db->records[i].id == id) {
      return &db->records[i];
    }
  }
  return NULL;
}

// Search the database for a record by name
Record* search_record_by_name(Database* db, char* name) {
  for (int i = 0; i < db->num_records; i++) {
    if (strcmp(db->records[i].name, name) == 0) {
      return &db->records[i];
    }
  }
  return NULL;
}

// Delete a record from the database by ID
void delete_record_by_id(Database* db, int id) {
  for (int i = 0; i < db->num_records; i++) {
    if (db->records[i].id == id) {
      db->records[i] = db->records[db->num_records - 1];
      db->num_records--;
      return;
    }
  }
}

// Delete a record from the database by name
void delete_record_by_name(Database* db, char* name) {
  for (int i = 0; i < db->num_records; i++) {
    if (strcmp(db->records[i].name, name) == 0) {
      db->records[i] = db->records[db->num_records - 1];
      db->num_records--;
      return;
    }
  }
}

// Update a record in the database by ID
void update_record_by_id(Database* db, int id, Record* record) {
  for (int i = 0; i < db->num_records; i++) {
    if (db->records[i].id == id) {
      db->records[i] = *record;
      return;
    }
  }
}

// Update a record in the database by name
void update_record_by_name(Database* db, char* name, Record* record) {
  for (int i = 0; i < db->num_records; i++) {
    if (strcmp(db->records[i].name, name) == 0) {
      db->records[i] = *record;
      return;
    }
  }
}

// Create a new record and add it to the database
Record* create_record(int id, char* name, char* address, char* phone) {
  Record* record = malloc(sizeof(Record));
  record->id = id;
  strcpy(record->name, name);
  strcpy(record->address, address);
  strcpy(record->phone, phone);
  return record;
}

// Main function
int main() {
  // Create a new database
  Database* db = create_database();

  // Add some records to the database
  add_record(db, create_record(1, "John Doe", "123 Main Street", "555-1212"));
  add_record(db, create_record(2, "Jane Doe", "456 Elm Street", "555-1213"));
  add_record(db, create_record(3, "John Smith", "789 Oak Street", "555-1214"));

  // Print the database
  printf("Database:\n");
  print_database(db);

  // Search the database for a record by ID
  Record* record = search_record_by_id(db, 2);
  if (record != NULL) {
    printf("Record found:\n");
    printf("  ID: %d\n", record->id);
    printf("  Name: %s\n", record->name);
    printf("  Address: %s\n", record->address);
    printf("  Phone: %s\n", record->phone);
  } else {
    printf("Record not found.\n");
  }

  // Search the database for a record by name
  record = search_record_by_name(db, "Jane Doe");
  if (record != NULL) {
    printf("Record found:\n");
    printf("  ID: %d\n", record->id);
    printf("  Name: %s\n", record->name);
    printf("  Address: %s\n", record->address);
    printf("  Phone: %s\n", record->phone);
  } else {
    printf("Record not found.\n");
  }

  // Update a record in the database by ID
  record = create_record(2, "Jane Smith", "456 Elm Street", "555-1215");
  update_record_by_id(db, 2, record);

  // Print the database
  printf("Database:\n");
  print_database(db);

  // Delete a record from the database by ID
  delete_record_by_id(db, 1);

  // Print the database
  printf("Database:\n");
  print_database(db);

  // Delete a record from the database by name
  delete_record_by_name(db, "Jane Smith");

  // Print the database
  printf("Database:\n");
  print_database(db);

  return 0;
}