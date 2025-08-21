//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main() {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  const char *sql;
  int rc;
  char *err;
  int count;

  rc = sqlite3_open("example.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n",
      sqlite3_errmsg(db));
    return EXIT_FAILURE;
  }

  sql = "SELECT * FROM example_table;";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing statement: %s\n",
      sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return EXIT_FAILURE;
  }

  count = 0;
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    int id;
    char *name;

    id = sqlite3_column_int(stmt, 0);
    name = (char *) sqlite3_column_text(stmt, 1);

    printf("%d %s\n", id, name);
    count++;
  }

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Error executing statement: %s\n",
      sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return EXIT_FAILURE;
  }

  printf("Total rows: %d\n", count);

  sqlite3_finalize(stmt);
  sqlite3_close(db);

  return EXIT_SUCCESS;
}