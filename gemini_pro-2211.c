//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// The main function
int main() {
  // Open the database
  sqlite3 *db;
  int rc = sqlite3_open("chinook.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the statement
  sqlite3_stmt *stmt;
  const char *sql = "SELECT * FROM artists"
                    " WHERE name LIKE ?1"
                    " ORDER BY name";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Bind the parameter
  const char *pattern = "%Queen%";
  rc = sqlite3_bind_text(stmt, 1, pattern, -1, SQLITE_STATIC);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot bind parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Execute the statement
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Get the column values
    int id = sqlite3_column_int(stmt, 0);
    const char *name = sqlite3_column_text(stmt, 1);

    // Print the results
    printf("%d: %s\n", id, name);
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}