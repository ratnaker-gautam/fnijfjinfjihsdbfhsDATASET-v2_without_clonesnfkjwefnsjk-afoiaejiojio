//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
  // Initialize the database connection
  sqlite3 *db;
  int rc = sqlite3_open("test.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the SQL statement
  sqlite3_stmt *stmt;
  rc = sqlite3_prepare_v2(db, "SELECT * FROM test_table WHERE name = ? AND age > ?", -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Bind the parameters to the statement
  rc = sqlite3_bind_text(stmt, 1, "John", -1, SQLITE_STATIC);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot bind parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  rc = sqlite3_bind_int(stmt, 2, 20);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot bind parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Execute the statement and fetch the results
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Get the column values
    int id = sqlite3_column_int(stmt, 0);
    const char *name = sqlite3_column_text(stmt, 1);
    int age = sqlite3_column_int(stmt, 2);

    // Print the results
    printf("%d %s %d\n", id, name, age);
  }

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Cannot execute statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Finalize the statement and close the database connection
  sqlite3_finalize(stmt);
  sqlite3_close(db);

  return 0;
}