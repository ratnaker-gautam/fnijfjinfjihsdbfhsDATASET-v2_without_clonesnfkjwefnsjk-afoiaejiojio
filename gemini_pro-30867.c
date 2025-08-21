//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// A database is a collection of tables, and a table is a collection of records.
// Each record has a set of fields, and each field has a value.

// A query is a request for data from a database.
// A cursor is a pointer to a record in a table.

int main() {
  // Open a database connection.
  sqlite3 *db;
  int rc = sqlite3_open("mydb.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare a query.
  sqlite3_stmt *stmt;
  rc = sqlite3_prepare_v2(db, "SELECT * FROM people WHERE name LIKE ?", -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Bind a value to the query.
  rc = sqlite3_bind_text(stmt, 1, "John%", -1, SQLITE_TRANSIENT);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error binding value: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Execute the query.
  rc = sqlite3_step(stmt);
  if (rc == SQLITE_ROW) {
    // Get the values from the record.
    int id = sqlite3_column_int(stmt, 0);
    const char *name = sqlite3_column_text(stmt, 1);
    int age = sqlite3_column_int(stmt, 2);

    // Print the values.
    printf("ID: %d, Name: %s, Age: %d\n", id, name, age);
  } else if (rc == SQLITE_DONE) {
    // No more records.
    printf("No more records.\n");
  } else {
    // An error occurred.
    fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Finalize the statement.
  sqlite3_finalize(stmt);

  // Close the database connection.
  sqlite3_close(db);

  return 0;
}