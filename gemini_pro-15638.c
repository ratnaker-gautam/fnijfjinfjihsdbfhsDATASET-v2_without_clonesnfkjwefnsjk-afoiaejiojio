//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  int rc;
  double a, b, c;

  rc = sqlite3_open("math.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  rc = sqlite3_prepare_v2(db, "SELECT a, b, c FROM quadratic_equation WHERE a=? AND b=? AND c=?", -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  a = 1.0;
  b = -2.0;
  c = 1.0;

  sqlite3_bind_double(stmt, 1, a);
  sqlite3_bind_double(stmt, 2, b);
  sqlite3_bind_double(stmt, 3, c);

  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    a = sqlite3_column_double(stmt, 0);
    b = sqlite3_column_double(stmt, 1);
    c = sqlite3_column_double(stmt, 2);

    printf("a = %f, b = %f, c = %f\n", a, b, c);
  }

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Cannot execute statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  sqlite3_finalize(stmt);
  sqlite3_close(db);
  return 0;
}