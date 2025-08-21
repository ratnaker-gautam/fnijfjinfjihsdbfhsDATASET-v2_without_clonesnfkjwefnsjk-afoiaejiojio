//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Define the database file path
#define DB_FILE "mydb.db"

// Define the SQL query
#define SQL_QUERY "SELECT * FROM artists WHERE genre=?;"

// Define the callback function for the query results
static int callback(void *data, int argc, char **argv, char **azColName) {
  // Print the column names
  for (int i = 0; i < argc; i++) {
    printf("%s\t", azColName[i]);
  }
  printf("\n");

  // Print the row data
  for (int i = 0; i < argc; i++) {
    printf("%s\t", argv[i] ? argv[i] : "NULL");
  }
  printf("\n");

  return 0;
}

int main() {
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
  rc = sqlite3_prepare_v2(db, SQL_QUERY, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Bind the parameter to the SQL statement
  const char *genre = "Rock";
  rc = sqlite3_bind_text(stmt, 1, genre, -1, SQLITE_STATIC);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error binding parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Execute the SQL query
  rc = sqlite3_step(stmt);
  if (rc == SQLITE_ROW) {
    // Print the column names
    int columnCount = sqlite3_column_count(stmt);
    for (int i = 0; i < columnCount; i++) {
      printf("%s\t", sqlite3_column_name(stmt, i));
    }
    printf("\n");

    // Print the row data
    do {
      for (int i = 0; i < columnCount; i++) {
        printf("%s\t", sqlite3_column_text(stmt, i));
      }
      printf("\n");
    } while ((rc = sqlite3_step(stmt)) == SQLITE_ROW);
  } else if (rc == SQLITE_DONE) {
    printf("No results found.\n");
  } else {
    fprintf(stderr, "Error executing query: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Finalize the SQL statement
  sqlite3_finalize(stmt);

  // Close the database connection
  sqlite3_close(db);

  return 0;
}