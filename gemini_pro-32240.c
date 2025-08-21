//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main() {
  // Open the database
  sqlite3 *db;
  int rc = sqlite3_open("test.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the statement
  sqlite3_stmt *stmt;
  const char *sql = "SELECT * FROM people WHERE name LIKE ?;";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Bind the parameter
  const char *name = "%John%";
  rc = sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error binding parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Execute the statement
  while (1) {
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
      // Print the results
      printf("%s\n", sqlite3_column_text(stmt, 0));
    } else if (rc == SQLITE_DONE) {
      // All rows have been processed
      break;
    } else {
      // An error occurred
      fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
      sqlite3_close(db);
      return 1;
    }
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}