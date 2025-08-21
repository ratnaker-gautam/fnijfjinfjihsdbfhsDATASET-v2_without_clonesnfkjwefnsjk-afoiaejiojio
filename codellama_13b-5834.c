//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: optimized
/*
 * C Database Querying Example Program
 *
 * This program demonstrates how to perform a query on a database using the
 * optimized style of programming.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_FILE "mydatabase.db"
#define SQL_QUERY "SELECT * FROM mytable WHERE id > ?"

int main() {
  sqlite3 *db;
  char *err_msg = 0;
  int rc;

  // Open the database
  rc = sqlite3_open(DB_FILE, &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the query
  sqlite3_stmt *stmt;
  rc = sqlite3_prepare_v2(db, SQL_QUERY, -1, &stmt, 0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to prepare query: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Bind the parameter
  rc = sqlite3_bind_int(stmt, 1, 10);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to bind parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Execute the query
  rc = sqlite3_step(stmt);
  if (rc != SQLITE_ROW) {
    fprintf(stderr, "Failed to execute query: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Print the results
  while (rc == SQLITE_ROW) {
    printf("id = %d\n", sqlite3_column_int(stmt, 0));
    printf("name = %s\n", sqlite3_column_text(stmt, 1));
    rc = sqlite3_step(stmt);
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}