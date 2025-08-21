//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main(int argc, char *argv[]) {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  int rc;
  const char *sql;
  int i;

  // Open the database
  rc = sqlite3_open("test.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Create a prepared statement
  sql = "SELECT * FROM test_table WHERE id = ?";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Bind the parameter
  rc = sqlite3_bind_int(stmt, 1, 1);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot bind parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Step through the results
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Print the results
    for (i = 0; i < sqlite3_column_count(stmt); i++) {
      printf("%s = %s\n", sqlite3_column_name(stmt, i), sqlite3_column_text(stmt, i));
    }
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}