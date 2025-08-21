//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
  // Oh my gosh! We're going to query a database!

  // Step 1: Open the database
  sqlite3 *db;
  int rc = sqlite3_open("my_database.db", &db);
  if (rc) {
    fprintf(stderr, "Could not open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Step 2: Prepare the query
  sqlite3_stmt *stmt;
  const char *sql = "SELECT * FROM users WHERE name = ?";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc) {
    fprintf(stderr, "Could not prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Step 3: Bind the parameter
  const char *name = "John Doe";
  rc = sqlite3_bind_text(stmt, 1, name, -1, SQLITE_TRANSIENT);
  if (rc) {
    fprintf(stderr, "Could not bind parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Step 4: Execute the query
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Wow, we got a result!
    int id = sqlite3_column_int(stmt, 0);
    const char *name = sqlite3_column_text(stmt, 1);
    const char *email = sqlite3_column_text(stmt, 2);
    printf("ID: %d, Name: %s, Email: %s\n", id, name, email);
  }

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Could not execute statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Step 5: Finalize the statement and close the database
  sqlite3_finalize(stmt);
  sqlite3_close(db);

  return 0;
}