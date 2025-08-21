//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  int rc;
  char *sql;
  const char *data = "callback function";

  // open the database
  rc = sqlite3_open("test.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // create a prepared statement
  sql = "SELECT * FROM test_table WHERE name = ?";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // bind the data to the statement
  rc = sqlite3_bind_text(stmt, 1, data, -1, SQLITE_STATIC);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot bind data: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // step through the results
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    int id = sqlite3_column_int(stmt, 0);
    char *name = sqlite3_column_text(stmt, 1);
    printf("%d %s\n", id, name);
  }

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // finalize the statement
  sqlite3_finalize(stmt);

  // close the database
  sqlite3_close(db);

  return 0;
}