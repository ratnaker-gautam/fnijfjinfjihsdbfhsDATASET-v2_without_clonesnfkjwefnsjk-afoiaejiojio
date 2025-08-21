//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main()
{
  sqlite3 *db;
  sqlite3_stmt *stmt;
  const char *tail;
  char *sql, *err;
  int rc;

  rc = sqlite3_open("test.db", &db);
  if (rc != SQLITE_OK)
  {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  sql = "SELECT * FROM foo WHERE bar = ?1";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, &tail);
  if (rc != SQLITE_OK)
  {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  sqlite3_bind_text(stmt, 1, "hello", -1, SQLITE_STATIC);

  while (1)
  {
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW)
    {
      printf("%s\n", sqlite3_column_text(stmt, 0));
    }
    else if (rc == SQLITE_DONE)
    {
      break;
    }
    else
    {
      fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
      sqlite3_finalize(stmt);
      sqlite3_close(db);
      return 1;
    }
  }

  sqlite3_finalize(stmt);
  sqlite3_close(db);

  return 0;
}