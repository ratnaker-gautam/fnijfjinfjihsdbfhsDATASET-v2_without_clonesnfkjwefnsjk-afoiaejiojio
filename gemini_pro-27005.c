//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_FILE "mydb.sqlite"

int main(int argc, char *argv[]) {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  int rc;
  char *sql;
  const char *tail;
  int num_cols;
  int num_rows;
  int i, j;

  // Open the database
  rc = sqlite3_open(DB_FILE, &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the statement
  sql = "SELECT * FROM mytable WHERE name LIKE ?1";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, &tail);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Bind the parameter
  sqlite3_bind_text(stmt, 1, "John%", -1, SQLITE_STATIC);

  // Execute the statement
  rc = sqlite3_step(stmt);
  if (rc != SQLITE_ROW) {
    fprintf(stderr, "No results\n");
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Get the number of columns and rows
  num_cols = sqlite3_column_count(stmt);
  num_rows = 0;
  do {
    num_rows++;
  } while (sqlite3_step(stmt) == SQLITE_ROW);

  // Print the results
  printf("Results:\n");
  for (i = 0; i < num_rows; i++) {
    sqlite3_reset(stmt);
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
      fprintf(stderr, "Cannot fetch row %d\n", i);
      sqlite3_finalize(stmt);
      sqlite3_close(db);
      return 1;
    }
    for (j = 0; j < num_cols; j++) {
      printf("%s = %s\n", sqlite3_column_name(stmt, j), sqlite3_column_text(stmt, j));
    }
    printf("\n");
  }

  // Finalize the statement and close the database
  sqlite3_finalize(stmt);
  sqlite3_close(db);

  return 0;
}