//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main() {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  int rc;
  const char *sql;
  const char *data = "John";
  int age = 30;

  rc = sqlite3_open("test.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  sql = "CREATE TABLE IF NOT EXISTS people (name TEXT, age INTEGER)";
  rc = sqlite3_prepare(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Cannot create table: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  sql = "INSERT INTO people (name, age) VALUES (?, ?)";
  rc = sqlite3_prepare(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }
  sqlite3_bind_text(stmt, 1, data, -1, SQLITE_STATIC);
  sqlite3_bind_int(stmt, 2, age);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Cannot insert data: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  sql = "SELECT * FROM people WHERE name = ?";
  rc = sqlite3_prepare(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }
  sqlite3_bind_text(stmt, 1, data, -1, SQLITE_STATIC);
  while (1) {
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
      printf("%s %d\n", sqlite3_column_text(stmt, 0), sqlite3_column_int(stmt, 1));
    } else if (rc == SQLITE_DONE) {
      break;
    } else {
      fprintf(stderr, "Cannot query data: %s\n", sqlite3_errmsg(db));
      sqlite3_close(db);
      return 1;
    }
  }
  sqlite3_finalize(stmt);

  sqlite3_close(db);

  return 0;
}