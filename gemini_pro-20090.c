//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

int main() {
  // Open the database
  sqlite3 *db;
  int rc = sqlite3_open("mydb.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the SQL statement
  sqlite3_stmt *stmt;
  const char *sql = "SELECT * FROM users WHERE username LIKE ?;";
  rc = sqlite3_prepare_v2(db, sql, strlen(sql), &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Bind the parameter to the statement
  const char *username = "%john%";
  rc = sqlite3_bind_text(stmt, 1, username, strlen(username), NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error binding parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Execute the statement
  rc = sqlite3_step(stmt);
  while (rc == SQLITE_ROW) {
    // Get the column values
    int id = sqlite3_column_int(stmt, 0);
    const char *name = sqlite3_column_text(stmt, 1);
    int age = sqlite3_column_int(stmt, 2);

    // Print the results
    printf("ID: %d, Name: %s, Age: %d\n", id, name, age);

    // Move to the next row
    rc = sqlite3_step(stmt);
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}