//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main() {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  int rc;

  // Open a connection to the database
  rc = sqlite3_open(":memory:", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Create a table
  rc = sqlite3_exec(db, "CREATE TABLE people (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)", NULL, NULL, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot create table: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Insert some data into the table
  rc = sqlite3_exec(db, "INSERT INTO people (name, age) VALUES ('John', 30)", NULL, NULL, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot insert data: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  rc = sqlite3_exec(db, "INSERT INTO people (name, age) VALUES ('Mary', 25)", NULL, NULL, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot insert data: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare a query to select all data from the table
  rc = sqlite3_prepare_v2(db, "SELECT * FROM people", -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Step through the results of the query
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Get the values from the current row
    int id = sqlite3_column_int(stmt, 0);
    char *name = (char *)sqlite3_column_text(stmt, 1);
    int age = sqlite3_column_int(stmt, 2);

    // Print the values
    printf("id: %d, name: %s, age: %d\n", id, name, age);
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the connection to the database
  sqlite3_close(db);

  return 0;
}