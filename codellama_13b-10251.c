//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: sophisticated
/*
 * C Database Querying Example Program
 *
 * This program demonstrates how to perform basic operations on a C database.
 * It creates a database, inserts data, queries the data, and deletes the database.
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_FILE "example.db"
#define TABLE_NAME "example_table"

int main() {
  sqlite3 *db;
  char *err_msg = 0;
  int rc;

  // Create database
  rc = sqlite3_open(DB_FILE, &db);
  if (rc) {
    fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Create table
  char *sql = "CREATE TABLE " TABLE_NAME " (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)";
  rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", err_msg);
    sqlite3_free(err_msg);
    sqlite3_close(db);
    return 1;
  }

  // Insert data
  sql = "INSERT INTO " TABLE_NAME " (name, age) VALUES ('Alice', 30)";
  rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", err_msg);
    sqlite3_free(err_msg);
    sqlite3_close(db);
    return 1;
  }

  sql = "INSERT INTO " TABLE_NAME " (name, age) VALUES ('Bob', 35)";
  rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", err_msg);
    sqlite3_free(err_msg);
    sqlite3_close(db);
    return 1;
  }

  // Query data
  sql = "SELECT * FROM " TABLE_NAME " WHERE age > 30";
  rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", err_msg);
    sqlite3_free(err_msg);
    sqlite3_close(db);
    return 1;
  }

  // Delete database
  rc = sqlite3_close(db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Can't close database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  return 0;
}