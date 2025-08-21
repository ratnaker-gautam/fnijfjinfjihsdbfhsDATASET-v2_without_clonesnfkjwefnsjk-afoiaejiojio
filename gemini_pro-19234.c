//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Define the database file name
#define DB_FILE "cyberpunk_database.db"

// Define the query to retrieve data from the database
#define QUERY "SELECT * FROM cyborgs WHERE name LIKE '%Blade%'"

// Main function
int main() {
  // Initialize the database connection
  sqlite3 *db;
  int rc = sqlite3_open(DB_FILE, &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return EXIT_FAILURE;
  }

  // Prepare the query statement
  sqlite3_stmt *stmt;
  rc = sqlite3_prepare_v2(db, QUERY, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return EXIT_FAILURE;
  }

  // Execute the query
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Retrieve the data from the current row
    int id = sqlite3_column_int(stmt, 0);
    char *name = (char *)sqlite3_column_text(stmt, 1);
    int age = sqlite3_column_int(stmt, 2);
    int strength = sqlite3_column_int(stmt, 3);

    // Print the data
    printf("Cyborg #%d: %s (age: %d, strength: %d)\n", id, name, age, strength);
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database connection
  sqlite3_close(db);

  return EXIT_SUCCESS;
}