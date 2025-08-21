//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define MAX_NUMBERS 100

int main() {
  sqlite3* db;
  sqlite3_stmt *stmt;
  int i, n, result;
  double numbers[MAX_NUMBERS];
  int count = 0;

  if (sqlite3_open("numbers.db", &db)!= SQLITE_OK) {
    printf("Can't open database: %s\n", sqlite3_errmsg(db));
    return 1;
  }

  if (sqlite3_exec(db, "CREATE TABLE numbers (number INTEGER)", NULL, NULL, NULL)!= SQLITE_OK) {
    printf("Can't create table: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  for (i = 0; i < MAX_NUMBERS; i++) {
    numbers[i] = rand() % 100;
    if (sqlite3_exec(db, "INSERT INTO numbers VALUES (?)", NULL, NULL, NULL)!= SQLITE_OK) {
      printf("Can't insert number: %s\n", sqlite3_errmsg(db));
      sqlite3_close(db);
      return 1;
    }
  }

  if (sqlite3_prepare_v2(db, "SELECT MAX(number) FROM numbers", -1, &stmt, NULL)!= SQLITE_OK) {
    printf("Can't prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  if (sqlite3_step(stmt)!= SQLITE_ROW) {
    printf("Can't execute statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  result = sqlite3_column_double(stmt, 0);

  printf("Largest number: %f\n", result);

  sqlite3_finalize(stmt);
  sqlite3_close(db);

  return 0;
}