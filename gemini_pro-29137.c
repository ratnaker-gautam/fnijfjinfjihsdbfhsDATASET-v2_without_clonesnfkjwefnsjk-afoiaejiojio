//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
  sqlite3 *db;
  int rc;

  // Open the database
  rc = sqlite3_open("my.db", &db);
  if (rc) {
    fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the statement
  sqlite3_stmt *stmt;
  const char *sql = "SELECT * FROM my_table WHERE name = ?";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc) {
    fprintf(stderr, "Can't prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Bind the parameter
  const char *name = "John Doe";
  rc = sqlite3_bind_text(stmt, 1, name, -1, NULL);
  if (rc) {
    fprintf(stderr, "Can't bind parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Step through the results
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Get the column values
    int id = sqlite3_column_int(stmt, 0);
    const char *name = (const char *)sqlite3_column_text(stmt, 1);
    double salary = sqlite3_column_double(stmt, 2);

    // Print the results
    printf("%d %s %f\n", id, name, salary);
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}