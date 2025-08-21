//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Declare a callback function to print the Romeo and Juliet lines
static int callback(void *data, int argc, char **argv, char **azColName) {
  int i;
  printf("Romeo: ");
  for (i = 0; i < argc; i++) {
    printf("%s\n", argv[i] ? argv[i] : "NULL");
  }
  printf("\nJuliet: ");
  for (i = 0; i < argc; i++) {
    printf("%s\n", argv[i] ? argv[i] : "NULL");
  }
  printf("\n");
  return 0;
}

int main(int argc, char *argv[]) {
  // Check if the database file exists
  if (argc < 2) {
    printf("Usage: %s <database file>\n", argv[0]);
    return 1;
  }

  // Open the database
  sqlite3 *db;
  char *zErrMsg = 0;
  int rc = sqlite3_open(argv[1], &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the SQL statement to select the Romeo and Juliet lines
  char *sql = "SELECT * FROM Romeo_and_Juliet WHERE Speaker='Romeo' OR Speaker='Juliet';";
  sqlite3_stmt *stmt;
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Can't prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Execute the statement and print the results
  rc = sqlite3_step(stmt);
  while (rc == SQLITE_ROW) {
    callback(NULL, 0, NULL, NULL);
    rc = sqlite3_step(stmt);
  }
  sqlite3_finalize(stmt);
  sqlite3_close(db);
  return 0;
}