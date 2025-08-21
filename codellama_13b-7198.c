//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: scientific
/*
 * Program: Unique C Database Querying Example Program
 * Author: [Your Name]
 * Date: [Today's Date]
 *
 * Purpose: To demonstrate how to query a database in C using the SQLite library.
 */

#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main(int argc, char *argv[]) {
  // Open the database
  sqlite3 *db;
  char *zErrMsg = 0;
  int rc = sqlite3_open("mydatabase.db", &db);

  if (rc) {
    fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
    return 1;
  }

  // Create the SQL statement
  char *sql = "SELECT * FROM mytable WHERE column1 = 'value1' AND column2 > 10";

  // Execute the SQL statement
  sqlite3_stmt *stmt;
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Print the results
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("column1 = %s, column2 = %d\n", sqlite3_column_text(stmt, 0), sqlite3_column_int(stmt, 1));
  }

  // Finalize and close the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}