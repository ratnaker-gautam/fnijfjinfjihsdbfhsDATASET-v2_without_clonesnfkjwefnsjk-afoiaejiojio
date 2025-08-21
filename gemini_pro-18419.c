//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_FILE "database.sqlite"
#define TABLE_NAME "people"
#define ID_COL "id"
#define NAME_COL "name"
#define AGE_COL "age"

int main() {
  // Open the database connection
  sqlite3 *db;
  int rc = sqlite3_open(DB_FILE, &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Create the table if it doesn't exist
  char *sql = "CREATE TABLE IF NOT EXISTS " TABLE_NAME " (" ID_COL " INTEGER PRIMARY KEY, " NAME_COL " TEXT, " AGE_COL " INTEGER)";
  rc = sqlite3_exec(db, sql, NULL, NULL, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error creating table: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Create the index if it doesn't exist
  sql = "CREATE INDEX IF NOT EXISTS idx_" TABLE_NAME "_" NAME_COL " ON " TABLE_NAME " (" NAME_COL ")";
  rc = sqlite3_exec(db, sql, NULL, NULL, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error creating index: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Insert some data into the table
  sql = "INSERT INTO " TABLE_NAME " (" NAME_COL ", " AGE_COL ") VALUES ('John', 30)";
  rc = sqlite3_exec(db, sql, NULL, NULL, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error inserting data: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  sql = "INSERT INTO " TABLE_NAME " (" NAME_COL ", " AGE_COL ") VALUES ('Jane', 25)";
  rc = sqlite3_exec(db, sql, NULL, NULL, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error inserting data: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Query the table using the index
  sql = "SELECT * FROM " TABLE_NAME " WHERE " NAME_COL " = 'John'";
  sqlite3_stmt *stmt;
  rc = sqlite3_prepare(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  rc = sqlite3_step(stmt);
  if (rc == SQLITE_ROW) {
    // Print the results
    printf("ID: %d\n", sqlite3_column_int(stmt, 0));
    printf("Name: %s\n", sqlite3_column_text(stmt, 1));
    printf("Age: %d\n", sqlite3_column_int(stmt, 2));
  } else if (rc == SQLITE_DONE) {
    printf("No results found.\n");
  } else {
    fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Finalize the statement
  rc = sqlite3_finalize(stmt);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error finalizing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Close the database connection
  sqlite3_close(db);

  return 0;
}