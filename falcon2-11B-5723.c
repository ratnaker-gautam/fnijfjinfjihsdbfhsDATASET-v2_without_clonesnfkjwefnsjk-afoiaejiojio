//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main(int argc, char *argv[]) {
  // Connect to database
  sqlite3 *db;
  char *zErrMsg = 0;
  int rc;
  if (sqlite3_open("database.db", &db)!= SQLITE_OK) {
    fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }

  // Create a table if it doesn't exist
  char *sqlCreateTable = "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER);";
  rc = sqlite3_exec(db, sqlCreateTable, 0, 0, &zErrMsg);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", zErrMsg);
    sqlite3_free(zErrMsg);
    sqlite3_close(db);
    exit(1);
  }

  // Insert some users
  sqlite3_stmt *stmt;
  rc = sqlite3_prepare_v2(db, "INSERT INTO users VALUES (?,?,?)", -1, &stmt, 0);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_bind_text(stmt, 1, "John Doe", -1, 0);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_bind_int(stmt, 2, 30);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_bind_int(stmt, 3, 1);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_step(stmt);
  if (rc!= SQLITE_DONE) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }
  sqlite3_finalize(stmt);

  // Query users who are 30 or older
  rc = sqlite3_prepare_v2(db, "SELECT name, age FROM users WHERE age >= 30;", -1, &stmt, 0);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("Name: %s, Age: %d\n", sqlite3_column_text(stmt, 0), sqlite3_column_int(stmt, 1));
  }
  sqlite3_finalize(stmt);

  // Close database connection
  sqlite3_close(db);

  return 0;
}