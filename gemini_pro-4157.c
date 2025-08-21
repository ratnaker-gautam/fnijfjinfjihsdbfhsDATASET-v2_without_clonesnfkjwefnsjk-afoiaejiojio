//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// A simple program that queries a database and prints the results.

int main(int argc, char* argv[]) {
  // Check if the user provided the database file name.
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <database file>\n", argv[0]);
    return 1;
  }

  // Open the database file.
  sqlite3* db;
  int rc = sqlite3_open(argv[1], &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the SQL statement.
  sqlite3_stmt* stmt;
  rc = sqlite3_prepare_v2(db, "SELECT * FROM people WHERE age > ?", -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Bind the age parameter to the statement.
  int age = 20;
  rc = sqlite3_bind_int(stmt, 1, age);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot bind parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Execute the statement.
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Get the column values.
    int id = sqlite3_column_int(stmt, 0);
    const char* name = (const char*)sqlite3_column_text(stmt, 1);
    int age = sqlite3_column_int(stmt, 2);

    // Print the column values.
    printf("%d %s %d\n", id, name, age);
  }

  // Finalize the statement.
  sqlite3_finalize(stmt);

  // Close the database file.
  sqlite3_close(db);

  return 0;
}