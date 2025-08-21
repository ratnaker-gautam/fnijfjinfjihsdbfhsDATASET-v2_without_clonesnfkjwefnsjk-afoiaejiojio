//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: immersive
/*
 * Unique C Database querying example program in an immersive style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sqlite3.h>

int main() {
  // Connect to the database
  sqlite3 *db;
  char *zErrMsg = 0;
  int rc = sqlite3_open("database.db", &db);
  if (rc) {
    fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
    return(0);
  }

  // Create a new table
  char *sql = "CREATE TABLE IF NOT EXISTS mytable (id INTEGER PRIMARY KEY, name TEXT, age INTEGER);";
  char *err_msg = 0;
  rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", err_msg);
    sqlite3_free(err_msg);
    return(0);
  }

  // Insert data into the table
  sql = "INSERT INTO mytable (name, age) VALUES ('Alice', 30), ('Bob', 35), ('Charlie', 25);";
  rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", err_msg);
    sqlite3_free(err_msg);
    return(0);
  }

  // Print all the records in the table
  sql = "SELECT * FROM mytable;";
  sqlite3_stmt *stmt;
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", err_msg);
    sqlite3_free(err_msg);
    return(0);
  }
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    int id = sqlite3_column_int(stmt, 0);
    char *name = (char *)sqlite3_column_text(stmt, 1);
    int age = sqlite3_column_int(stmt, 2);
    printf("%d\t%s\t%d\n", id, name, age);
  }

  // Close the database
  sqlite3_close(db);

  return 0;
}