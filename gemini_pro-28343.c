//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  int rc;

  // Open the database file
  rc = sqlite3_open("test.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the SQL statement
  rc = sqlite3_prepare_v2(db, "SELECT * FROM students WHERE gpa > ?", -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Bind the GPA parameter
  rc = sqlite3_bind_double(stmt, 1, 3.5);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot bind parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Step through the results
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Get the column values
    int id = sqlite3_column_int(stmt, 0);
    const char *name = sqlite3_column_text(stmt, 1);
    double gpa = sqlite3_column_double(stmt, 2);

    // Print the results
    printf("%d %s %.2f\n", id, name, gpa);
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}