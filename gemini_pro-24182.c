//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Define the maximum length of a SQL statement
#define SQL_STATEMENT_MAX_LENGTH 1024

// Define the number of columns in the result set
#define RESULT_SET_COLUMNS 5

// Define the maximum length of a column value
#define COLUMN_VALUE_MAX_LENGTH 256

// Define the callback function for the sqlite3_exec() function
static int callback(void *NotUsed, int argc, char **argv, char **azColName) {
  int i;

  // Print the column names
  for (i = 0; i < argc; i++) {
    printf("%s\t", azColName[i]);
  }

  printf("\n");

  // Print the column values
  for (i = 0; i < argc; i++) {
    printf("%s\t", argv[i] ? argv[i] : "NULL");
  }

  printf("\n");

  return 0;
}

int main() {
  // Open the database
  sqlite3 *db;
  int rc = sqlite3_open("example.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the SQL statement
  char *sql = "SELECT * FROM example_table WHERE name LIKE '%John%'";
  sqlite3_stmt *stmt;
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Execute the SQL statement
  rc = sqlite3_step(stmt);
  while (rc == SQLITE_ROW) {
    // Get the column values
    char *name = (char *)sqlite3_column_text(stmt, 0);
    char *email = (char *)sqlite3_column_text(stmt, 1);
    char *phone = (char *)sqlite3_column_text(stmt, 2);
    char *address = (char *)sqlite3_column_text(stmt, 3);
    char *city = (char *)sqlite3_column_text(stmt, 4);

    // Print the column values
    printf("Name: %s\n", name);
    printf("Email: %s\n", email);
    printf("Phone: %s\n", phone);
    printf("Address: %s\n", address);
    printf("City: %s\n", city);
    printf("\n");

    // Get the next row of results
    rc = sqlite3_step(stmt);
  }

  // Finalize the SQL statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}