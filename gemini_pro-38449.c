//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
  // Open a database.
  sqlite3 *db;
  int rc = sqlite3_open("test.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare a statement.
  sqlite3_stmt *stmt;
  rc = sqlite3_prepare_v2(db, "SELECT * FROM test_table WHERE name = ?", -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Bind values to the statement.
  rc = sqlite3_bind_text(stmt, 1, "John", -1, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error binding values: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Step through the results.
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Get the values from the row.
    int id = sqlite3_column_int(stmt, 0);
    const char *name = sqlite3_column_text(stmt, 1);
    int age = sqlite3_column_int(stmt, 2);

    // Print the values.
    printf("ID: %d, Name: %s, Age: %d\n", id, name, age);
  }

  // Finalize the statement.
  sqlite3_finalize(stmt);

  // Close the database.
  sqlite3_close(db);

  return 0;
}