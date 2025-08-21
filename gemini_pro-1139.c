//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Declare the functions of the program
int main(int argc, char* argv[]);
int callback(void*, int, char**, char**);

// Define the main function of the program
int main(int argc, char* argv[]) {
  // Declare the variables of the program
  sqlite3* db;
  sqlite3_stmt* stmt;
  int rc;
  char* sql;

  // Open the database
  rc = sqlite3_open("database.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the SQL statement
  sql = "SELECT * FROM users WHERE name LIKE '%John%'";
  rc = sqlite3_prepare(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Execute the SQL statement
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Print the results of the query
    printf("%s\n", sqlite3_column_text(stmt, 0));
  }

  // Finalize the SQL statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}

// Define the callback function of the program
int callback(void* data, int argc, char** argv, char** azColName) {
  // Print the results of the query
  for (int i = 0; i < argc; i++) {
    printf("%s = %s\n", azColName[i], argv[i]);
  }

  return 0;
}