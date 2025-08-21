//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// A C Database querying example program in the style of Ada Lovelace.

// This program a database of Ada Lovelace's notes on the Analytical Engine.
// The database contains a table called "notes" with the following columns:
//
// * id: The primary key for the table.
// * date: The date the note was written.
// * title: The title of the note.
// * content: The content of the note.

// The program will prompt the user for a query to execute against the database.
// The query can be any valid SQL statement.

// The program will then execute the query and print the results to the console.

int main() {
  // Open the database.
  sqlite3 *db;
  int rc = sqlite3_open("ada_notes.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Could not open database: %s\n", sqlite3_errmsg(db));
    return 1;
  }

  // Prompt the user for a query.
  printf("Enter a query to execute against the database:\n");
  char query[1024];
  fgets(query, sizeof(query), stdin);

  // Execute the query.
  sqlite3_stmt *stmt;
  rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Could not prepare statement: %s\n", sqlite3_errmsg(db));
    return 1;
  }

  // Print the results of the query.
  int columns = sqlite3_column_count(stmt);
  for (int i = 0; i < columns; i++) {
    printf("%s\t", sqlite3_column_name(stmt, i));
  }
  printf("\n");

  while (sqlite3_step(stmt) == SQLITE_ROW) {
    for (int i = 0; i < columns; i++) {
      printf("%s\t", sqlite3_column_text(stmt, i));
    }
    printf("\n");
  }

  // Finalize the statement.
  sqlite3_finalize(stmt);

  // Close the database.
  sqlite3_close(db);

  return 0;
}