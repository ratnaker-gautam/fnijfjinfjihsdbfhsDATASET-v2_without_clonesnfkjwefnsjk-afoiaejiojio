//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main()
{
  sqlite3 *db;
  sqlite3_stmt *stmt;
  int rc;
  const char *sql = "SELECT * FROM employees WHERE department = ? AND salary > ?";
  char *zErrMsg = 0;
  int nrows = 0;

  rc = sqlite3_open("test.db", &db);
  if (rc != SQLITE_OK)
  {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK)
  {
    fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  sqlite3_bind_text(stmt, 1, "Sales", -1, SQLITE_STATIC);
  sqlite3_bind_int(stmt, 2, 10000);

  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
  {
    nrows++;
    printf("%s %s %d %s\n", sqlite3_column_text(stmt, 0), sqlite3_column_text(stmt, 1), sqlite3_column_int(stmt, 2), sqlite3_column_text(stmt, 3));
  }

  if (rc != SQLITE_DONE)
  {
    fprintf(stderr, "Error querying database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  printf("Total rows: %d\n", nrows);

  sqlite3_finalize(stmt);
  sqlite3_close(db);
  return 0;
}