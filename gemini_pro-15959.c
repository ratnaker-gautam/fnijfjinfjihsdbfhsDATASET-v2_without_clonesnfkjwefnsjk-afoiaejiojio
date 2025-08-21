//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  char *sql;
  int rc;
  int id;
  char *name;
  int age;
  char *city;

  // Open the database
  rc = sqlite3_open("mydb.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare the SQL statement
  sql = "SELECT * FROM people WHERE age > 21 AND city = 'New York'";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Step through the results
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    id = sqlite3_column_int(stmt, 0);
    name = (char *)sqlite3_column_text(stmt, 1);
    age = sqlite3_column_int(stmt, 2);
    city = (char *)sqlite3_column_text(stmt, 3);

    // Print the results
    printf("%d %s %d %s\n", id, name, age, city);
  }

  // Finalize the statement
  sqlite3_finalize(stmt);

  // Close the database
  sqlite3_close(db);

  return 0;
}