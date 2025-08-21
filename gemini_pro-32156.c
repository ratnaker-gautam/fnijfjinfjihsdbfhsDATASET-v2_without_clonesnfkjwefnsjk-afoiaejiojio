//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Define the maximum length of SQL statements
#define SQL_STATEMENT_MAX_LEN 256

// Define the maximum number of rows to return
#define MAX_ROWS 10

// Define the maximum length of each row
#define MAX_ROW_LEN 256

// Define the maximum number of columns
#define MAX_COLUMNS 10

// Define the maximum length of each column
#define MAX_COLUMN_LEN 256

// Define the database file name
#define DATABASE_FILE "mydb.db"

// Define the table name
#define TABLE_NAME "mytable"

// Define the column names
#define COLUMN_NAME "name"
#define COLUMN_AGE "age"
#define COLUMN_SALARY "salary"

// Declare the SQLite database connection
sqlite3 *db;

// Declare the SQL statement
char sql[SQL_STATEMENT_MAX_LEN];

// Declare the prepared statement
sqlite3_stmt *stmt;

// Declare the row count
int rowCount;

// Declare the column count
int columnCount;

// Declare the row data
char rowData[MAX_ROWS][MAX_ROW_LEN];

// Declare the column data
char columnData[MAX_COLUMNS][MAX_COLUMN_LEN];

// Open the database connection
int openDatabase() {
  int rc = sqlite3_open(DATABASE_FILE, &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    return 1;
  }
  return 0;
}

// Close the database connection
int closeDatabase() {
  int rc = sqlite3_close(db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot close database: %s\n", sqlite3_errmsg(db));
    return 1;
  }
  return 0;
}

// Prepare the SQL statement
int prepareStatement() {
  int rc = sqlite3_prepare_v2(db, sql, strlen(sql), &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    return 1;
  }
  return 0;
}

// Execute the SQL statement
int executeStatement() {
  int rc = sqlite3_step(stmt);
  if (rc != SQLITE_ROW && rc != SQLITE_DONE) {
    fprintf(stderr, "Cannot execute statement: %s\n", sqlite3_errmsg(db));
    return 1;
  }
  return 0;
}

// Get the row count
int getRowCount() {
  rowCount = sqlite3_column_int(stmt, 0);
  return rowCount;
}

// Get the column count
int getColumnCount() {
  columnCount = sqlite3_column_count(stmt);
  return columnCount;
}

// Get the row data
int getRowData() {
  for (int i = 0; i < rowCount; i++) {
    for (int j = 0; j < columnCount; j++) {
      const char *data = sqlite3_column_text(stmt, j);
      if (data != NULL) {
        strcpy(rowData[i], data);
      } else {
        strcpy(rowData[i], "");
      }
    }
  }
  return 0;
}

// Get the column data
int getColumnData() {
  for (int i = 0; i < columnCount; i++) {
    const char *data = sqlite3_column_name(stmt, i);
    if (data != NULL) {
      strcpy(columnData[i], data);
    } else {
      strcpy(columnData[i], "");
    }
  }
  return 0;
}

// Print the results
int printResults() {
  printf("Rows: %d\n", rowCount);
  printf("Columns: %d\n", columnCount);
  for (int i = 0; i < rowCount; i++) {
    for (int j = 0; j < columnCount; j++) {
      printf("%s: %s\n", columnData[j], rowData[i]);
    }
  }
  return 0;
}

// Main function
int main() {
  // Open the database connection
  if (openDatabase() != 0) {
    return 1;
  }

  // Prepare the SQL statement
  snprintf(sql, SQL_STATEMENT_MAX_LEN, "SELECT * FROM %s", TABLE_NAME);
  if (prepareStatement() != 0) {
    return 1;
  }

  // Execute the SQL statement
  if (executeStatement() != 0) {
    return 1;
  }

  // Get the row count
  if (getRowCount() != 0) {
    return 1;
  }

  // Get the column count
  if (getColumnCount() != 0) {
    return 1;
  }

  // Get the row data
  if (getRowData() != 0) {
    return 1;
  }

  // Get the column data
  if (getColumnData() != 0) {
    return 1;
  }

  // Print the results
  if (printResults() != 0) {
    return 1;
  }

  // Close the database connection
  if (closeDatabase() != 0) {
    return 1;
  }

  return 0;
}