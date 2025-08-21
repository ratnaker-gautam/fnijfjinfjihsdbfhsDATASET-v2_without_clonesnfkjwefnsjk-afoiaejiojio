//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: portable
#include <stdlib.h>
#include <stdio.h>
#include <sqlite3.h>

/*
 * This program demonstrates how to query a SQLite database using the C API.
 */

int main(int argc, char **argv) {
  // Check if the user has provided the correct number of arguments.
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <database file> <query>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the database file.
  sqlite3 *db;
  int rc = sqlite3_open(argv[1], &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return EXIT_FAILURE;
  }

  // Prepare the query statement.
  sqlite3_stmt *stmt;
  rc = sqlite3_prepare_v2(db, argv[2], -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing query: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return EXIT_FAILURE;
  }

  // Execute the query.
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Get the values of the columns in the current row.
    int num_cols = sqlite3_column_count(stmt);
    for (int i = 0; i < num_cols; i++) {
      const char *col_name = sqlite3_column_name(stmt, i);
      const char *col_value = sqlite3_column_text(stmt, i);
      printf("%s: %s\n", col_name, col_value);
    }
    printf("\n");
  }

  // Check if there was an error executing the query.
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Error executing query: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return EXIT_FAILURE;
  }

  // Finalize the query statement.
  sqlite3_finalize(stmt);

  // Close the database file.
  sqlite3_close(db);

  return EXIT_SUCCESS;
}