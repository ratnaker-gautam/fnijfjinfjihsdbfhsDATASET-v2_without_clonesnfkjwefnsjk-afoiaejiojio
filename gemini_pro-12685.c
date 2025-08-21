//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main() {
  // Declare thy variables
  sqlite3 *db;
  sqlite3_stmt *stmt;
  char *zErrMsg = 0;
  int rc;
  char *sql;
  char *name;
  char *title;
  int age;

  // Open thy database
  rc = sqlite3_open("yeolde.db", &db);
  if (rc) {
    fprintf(stderr, "Could not open database: %s\n", sqlite3_errmsg(db));
    return 1;
  }

  // Prepare thy SQL statement
  sql = "SELECT * FROM people WHERE name LIKE ? AND title LIKE ? AND age > ?";
  rc = sqlite3_prepare_v2(db, sql, strlen(sql) + 1, &stmt, NULL);
  if (rc) {
    fprintf(stderr, "Could not prepare statement: %s\n", sqlite3_errmsg(db));
    return 1;
  }

  // Bind thy parameters
  sqlite3_bind_text(stmt, 1, "%John%", -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 2, "%Duke%", -1, SQLITE_STATIC);
  sqlite3_bind_int(stmt, 3, 20);

  // Execute thy query
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Fetch thy results
    name = (char *)sqlite3_column_text(stmt, 0);
    title = (char *)sqlite3_column_text(stmt, 1);
    age = sqlite3_column_int(stmt, 2);

    // Print thy results
    printf("%s, %s (%d)\n", name, title, age);
  }

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
    return 1;
  }

  // Finalize thy statement
  sqlite3_finalize(stmt);

  // Close thy database
  sqlite3_close(db);

  return 0;
}