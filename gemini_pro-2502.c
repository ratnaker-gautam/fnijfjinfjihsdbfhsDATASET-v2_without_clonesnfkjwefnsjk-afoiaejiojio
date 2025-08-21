//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
  // Open a database connection
  sqlite3 *db;
  int rc = sqlite3_open("my.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Could not open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare a query statement
  sqlite3_stmt *stmt;
  const char *sql = "SELECT * FROM my_table WHERE name = ?;";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Could not prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Bind a parameter to the query statement
  const char *name = "John";
  rc = sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Could not bind parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Execute the query statement
  rc = sqlite3_step(stmt);
  if (rc == SQLITE_ROW) {
    // Retrieve the column data
    int id = sqlite3_column_int(stmt, 0);
    const char *name = (const char *)sqlite3_column_text(stmt, 1);
    int age = sqlite3_column_int(stmt, 2);

    // Print the column data
    printf("ID: %d\n", id);
    printf("Name: %s\n", name);
    printf("Age: %d\n", age);
  } else if (rc == SQLITE_DONE) {
    // No results found
    printf("No results found.\n");
  } else {
    // An error occurred
    fprintf(stderr, "Could not execute statement: %s\n", sqlite3_errmsg(db));
  }

  // Finalize the query statement
  sqlite3_finalize(stmt);

  // Close the database connection
  sqlite3_close(db);

  return 0;
}