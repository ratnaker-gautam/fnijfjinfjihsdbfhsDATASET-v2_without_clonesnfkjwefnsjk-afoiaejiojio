//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// A custom macro to check for errors and print an error message if one occurs.
#define CHECK(X)                                                                     \
  if (X != SQLITE_OK) {                                                               \
    fprintf(stderr, "Error: %s\n", sqlite3_errmsg(db));                               \
    sqlite3_close(db);                                                                \
    exit(1);                                                                          \
  }

// A custom function to get a string from the user.
char *get_string(const char *prompt) {
  char *str = NULL;
  size_t len = 0;
  printf("%s", prompt);
  if (getline(&str, &len, stdin) == -1) {
    fprintf(stderr, "Error reading input.\n");
    exit(1);
  }
  str[strlen(str) - 1] = '\0'; // Remove the newline character at the end of the string.
  return str;
}

// A custom function to get an integer from the user.
int get_int(const char *prompt) {
  int num;
  printf("%s", prompt);
  if (scanf("%d", &num) != 1) {
    fprintf(stderr, "Error reading input.\n");
    exit(1);
  }
  getchar(); // Consume the newline character.
  return num;
}

int main() {
  // Open a database connection.
  sqlite3 *db;
  CHECK(sqlite3_open("database.db", &db));

  // Create a prepared statement to get all rows from the table.
  sqlite3_stmt *stmt;
  CHECK(sqlite3_prepare_v2(db, "SELECT * FROM students", -1, &stmt, NULL));

  // Execute the prepared statement and print the results.
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%d %s %d\n", sqlite3_column_int(stmt, 0), sqlite3_column_text(stmt, 1),
           sqlite3_column_int(stmt, 2));
  }

  // Clean up.
  sqlite3_finalize(stmt);
  sqlite3_close(db);

  return 0;
}