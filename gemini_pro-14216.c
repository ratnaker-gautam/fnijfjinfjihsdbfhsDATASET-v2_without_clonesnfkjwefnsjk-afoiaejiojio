//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_FILE "chinook.db"

int main(int argc, char** argv) {
  // Open the database connection
  sqlite3 *db;
  int rc = sqlite3_open(DB_FILE, &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the SQL statement
  sqlite3_stmt *stmt;
  const char *sql = "SELECT * FROM artists WHERE Name LIKE ?;";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Bind the search term to the statement
  const char *searchTerm = "%Beatles%";
  rc = sqlite3_bind_text(stmt, 1, searchTerm, -1, SQLITE_TRANSIENT);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error binding search term: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Execute the query
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Retrieve the column values
    int artistId = sqlite3_column_int(stmt, 0);
    const char *artistName = (const char *)sqlite3_column_text(stmt, 1);

    // Print the results
    printf("%d. %s\n", artistId, artistName);
  }

  // Check for errors
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Finalize the statement and close the database connection
  sqlite3_finalize(stmt);
  sqlite3_close(db);

  return 0;
}