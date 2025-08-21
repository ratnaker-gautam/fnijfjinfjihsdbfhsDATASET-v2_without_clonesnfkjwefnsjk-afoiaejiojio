//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define DB_FILE "mydb.db"

int main() {
  // Open the database file
  sqlite3 *db;
  int rc = sqlite3_open(DB_FILE, &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the SQL query
  sqlite3_stmt *stmt;
  const char *query = "SELECT * FROM users WHERE username = ? AND password = ?";
  rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing query: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Bind the parameters to the query
  const char *username = "admin";
  const char *password = "secret";
  sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 2, password, -1, SQLITE_STATIC);

  // Execute the query
  rc = sqlite3_step(stmt);
  if (rc == SQLITE_ROW) {
    // The query returned a row, which means the username and password are correct
    printf("Login successful!\n");
  } else if (rc == SQLITE_DONE) {
    // The query returned no rows, which means the username and password are incorrect
    printf("Login failed!\n");
  } else {
    // The query failed for some other reason
    fprintf(stderr, "Error executing query: %s\n", sqlite3_errmsg(db));
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}