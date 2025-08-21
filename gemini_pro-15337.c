//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
  // Open the database
  sqlite3 *db;
  int rc = sqlite3_open("my_db.sql", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }

  // Prepare the SQL statement
  sqlite3_stmt *stmt;
  const char *sql = "SELECT * FROM my_table WHERE name = ?";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    exit(1);
  }

  // Bind the parameter
  const char *name = "John";
  rc = sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    exit(1);
  }

  // Step through the results
  int count = 0;
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Get the values from the row
    int id = sqlite3_column_int(stmt, 0);
    const char *name = (const char *)sqlite3_column_text(stmt, 1);
    int age = sqlite3_column_int(stmt, 2);

    // Print the values
    printf("ID: %d, Name: %s, Age: %d\n", id, name, age);
    count++;
  }
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Error: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    exit(1);
  }

  // Finalize the statement and close the database
  sqlite3_finalize(stmt);
  sqlite3_close(db);

  return 0;
}