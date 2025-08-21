//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int query_database() {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  int rc;
  int count = 0;

  // Open the database file
  rc = sqlite3_open("database.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return EXIT_FAILURE;
  }

  // Prepare the query statement
  const char *sql = "SELECT * FROM table WHERE name = ?";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return EXIT_FAILURE;
  }

  // Bind the query parameter
  const char *name = "John Doe";
  rc = sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot bind parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return EXIT_FAILURE;
  }

  // Execute the query
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    printf("Row %d: %s\n", ++count, sqlite3_column_text(stmt, 0));
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return count;
}

int main() {
  int count = query_database();

  printf("Total rows found: %d\n", count);

  return EXIT_SUCCESS;
}