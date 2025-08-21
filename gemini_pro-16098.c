//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Helper function to check and handle SQLite errors
void check_sqlite_error(int rc, const char *errmsg) {
  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQLite error: %s\n", errmsg);
    exit(1);
  }
}

int main() {
  // Initialize the SQLite database
  sqlite3 *db;
  int rc = sqlite3_open("mydb.db", &db);
  check_sqlite_error(rc, sqlite3_errmsg(db));

  // Prepare a parameterized SQL query
  sqlite3_stmt *stmt;
  const char *sql = "SELECT * FROM users WHERE username LIKE ? AND age > ?";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  check_sqlite_error(rc, sqlite3_errmsg(db));

  // Bind parameters to the query
  const char *username_pattern = "%john%";
  int min_age = 21;
  sqlite3_bind_text(stmt, 1, username_pattern, -1, SQLITE_TRANSIENT);
  sqlite3_bind_int(stmt, 2, min_age);

  // Execute the query
  while ((rc = sqlite3_step(stmt)) != SQLITE_DONE) {
    check_sqlite_error(rc, sqlite3_errmsg(db));

    // Extract and print the results
    int id = sqlite3_column_int(stmt, 0);
    const char *username = sqlite3_column_text(stmt, 1);
    int age = sqlite3_column_int(stmt, 2);

    printf("User: %d | Username: %s | Age: %d\n", id, username, age);
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}