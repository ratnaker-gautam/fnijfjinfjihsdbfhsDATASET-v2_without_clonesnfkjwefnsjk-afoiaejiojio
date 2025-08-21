//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main() {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  const char *db_file = "example.db";
  char *sql;
  int rc;

  // Open the database
  rc = sqlite3_open(db_file, &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the SQL statement
  sql = "SELECT * FROM example_table WHERE field1 = ?";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Bind the parameter
  rc = sqlite3_bind_text(stmt, 1, "value", -1, SQLITE_TRANSIENT);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error binding parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Step through the results
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Get the data
    const char *field1 = sqlite3_column_text(stmt, 0);
    const char *field2 = sqlite3_column_text(stmt, 1);

    // Print the data
    printf("field1: %s, field2: %s\n", field1, field2);
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}