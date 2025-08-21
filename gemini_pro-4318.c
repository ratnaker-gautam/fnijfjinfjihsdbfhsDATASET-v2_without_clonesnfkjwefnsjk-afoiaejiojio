//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our very own database simulator! 🤪

// Define our wacky table structure
typedef struct {
  char *name;       // The name of the record (e.g., "John Doe")
  int age;           // The age of the record (e.g., 30)
  float height;      // The height of the record (e.g., 5.5)
  char favorite_food[50]; // The favorite food of the record (e.g., "pizza")
} Record;

// And our equally zany database
typedef struct {
  Record *records;   // An array of our wacky records
  int num_records;   // The number of records in our database
  int max_records;   // The maximum number of records our database can hold
} Database;

// Let's create our database and fill it with some silly data!
Database create_database() {
  Database db;
  db.max_records = 10; // Let's keep it small for now
  db.num_records = 0;
  db.records = malloc(sizeof(Record) * db.max_records); // Allocate memory for our records

  // Add some wacky records to our database
  Record john = {"John Doe", 30, 5.5, "pizza"};
  Record jane = {"Jane Smith", 25, 5.2, "tacos"};
  Record bob = {"Bob Jones", 40, 6.0, "hamburgers"};
  add_record(&db, john);
  add_record(&db, jane);
  add_record(&db, bob);

  return db;
}

// Add a new record to our database
void add_record(Database *db, Record record) {
  if (db->num_records == db->max_records) { // Check if we're out of space
    printf("Oops! Our database is full! Let's expand it a bit.\n");
    db->max_records *= 2; // Double the size of our database
    db->records = realloc(db->records, sizeof(Record) * db->max_records); // Allocate more memory
  }

  db->records[db->num_records] = record; // Add the new record
  db->num_records++; // Increment the number of records
}

// Print all the records in our database
void print_database(Database *db) {
  printf("Behold, our wacky database!\n");
  for (int i = 0; i < db->num_records; i++) {
    Record record = db->records[i];
    printf("Name: %s, Age: %d, Height: %.2f, Favorite Food: %s\n",
           record.name, record.age, record.height, record.favorite_food);
  }
}

// Cleanup our database
void destroy_database(Database *db) {
  printf("Time to say goodbye to our wacky database!\n");
  for (int i = 0; i < db->num_records; i++) {
    free(db->records[i].name); // Free the memory for each record's name
  }
  free(db->records); // Free the memory for the array of records
}

int main() {
  Database db = create_database(); // Create our wacky database
  print_database(&db); // Print all the silly records
  destroy_database(&db); // Cleanup our database when we're done

  return 0;
}