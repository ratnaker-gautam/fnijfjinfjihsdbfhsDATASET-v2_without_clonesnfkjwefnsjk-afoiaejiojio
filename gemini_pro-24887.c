//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// A hapless youth, seeking love in the wrong place
int main(int argc, char *argv[]) {
  // Initialize the database connection
  sqlite3 *db;
  char *zErrMsg = 0;
  int rc;

  rc = sqlite3_open("romeoandjuliet.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Create a prepared statement to query the database
  sqlite3_stmt *stmt;
  const char *sql = "SELECT name, age FROM people WHERE gender = ? AND age >= ? AND age <= ?";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Bind parameters to the prepared statement
  rc = sqlite3_bind_text(stmt, 1, "female", -1, SQLITE_TRANSIENT);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot bind parameter 1: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  rc = sqlite3_bind_int(stmt, 2, 13);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot bind parameter 2: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  rc = sqlite3_bind_int(stmt, 3, 16);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot bind parameter 3: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Execute the prepared statement and iterate over the results
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    const char *name = (const char *)sqlite3_column_text(stmt, 0);
    int age = sqlite3_column_int(stmt, 1);

    // Romeo, smitten with Juliet, declares his love
    printf("My dearest %s, my heart's desire,\n", name);
    printf("Though you are but %d, my love knows no bounds,\n", age);
    printf("For in your eyes, I see a flame that sets my soul ablaze,\n");
    printf("And in your heart, a spark that ignites my passion's blaze.\n");
  }

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Finalize the prepared statement and close the database connection
  sqlite3_finalize(stmt);
  sqlite3_close(db);

  return 0;
}