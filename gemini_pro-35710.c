//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main() {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  int rc;
  char *sql;
  const char *tail;
  int num_rows;
  int num_cols;
  int i, j;

  // Open the database
  rc = sqlite3_open("mydb.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the SQL statement
  sql = "SELECT * FROM mytable WHERE age > ? AND salary < ?";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, &tail);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Bind the parameters
  sqlite3_bind_int(stmt, 1, 20);
  sqlite3_bind_int(stmt, 2, 100000);

  // Execute the statement
  rc = sqlite3_step(stmt);
  if (rc == SQLITE_ROW) {
    // Get the number of rows and columns
    num_rows = sqlite3_column_count(stmt);
    num_cols = sqlite3_column_count(stmt);

    // Print the results
    for (i = 0; i < num_rows; i++) {
      for (j = 0; j < num_cols; j++) {
        printf("%s ", sqlite3_column_text(stmt, j));
      }
      printf("\n");
    }
  } else if (rc == SQLITE_DONE) {
    printf("No results found.\n");
  } else {
    fprintf(stderr, "Cannot execute statement: %s\n", sqlite3_errmsg(db));
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}