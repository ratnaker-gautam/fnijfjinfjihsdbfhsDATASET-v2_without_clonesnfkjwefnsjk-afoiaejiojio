//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define BOLD "\e[1m"
#define RED "\e[31m"
#define GREEN "\e[32m"
#define YELLOW "\e[33m"
#define BLUE "\e[34m"
#define MAGENTA "\e[35m"
#define CYAN "\e[36m"
#define RESET "\e[0m"

int main(int argc, char** argv) {
  // Open the database
  sqlite3 *db;
  char *zErrMsg = 0;
  int rc;

  rc = sqlite3_open("chinook.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the SQL statement
  sqlite3_stmt *stmt;
  const char *sql = "SELECT * FROM artists ORDER BY name";

  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Execute the SQL statement
  printf("%sArtists%s:\n", BOLD, RESET);
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%s%d%s | %s\n", CYAN, sqlite3_column_int(stmt, 0), RESET, sqlite3_column_text(stmt, 1));
  }

  // Finalize the SQL statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}