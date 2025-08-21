//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Error handling macro
#define CHECK_SQLITE_ERROR(res)                                         \
  if (res != SQLITE_OK) {                                                \
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));              \
    sqlite3_close(db);                                                    \
    return -1;                                                            \
  }

// Database querying example program
int main() {
  // Initialize database connection
  sqlite3 *db;
  int res = sqlite3_open("my_database.db", &db);
  CHECK_SQLITE_ERROR(res);

  // Prepare SQL statement
  sqlite3_stmt *stmt;
  const char *sql = "SELECT * FROM users WHERE name LIKE ?";
  res = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  CHECK_SQLITE_ERROR(res);

  // Bind parameters to SQL statement
  const char *search_term = "%John%";
  res = sqlite3_bind_text(stmt, 1, search_term, -1, NULL);
  CHECK_SQLITE_ERROR(res);

  // Execute SQL statement and iterate over results
  while ((res = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Retrieve column values
    int id = sqlite3_column_int(stmt, 0);
    const char *name = (const char *)sqlite3_column_text(stmt, 1);
    int age = sqlite3_column_int(stmt, 2);

    // Print results
    printf("ID: %d\n", id);
    printf("Name: %s\n", name);
    printf("Age: %d\n\n", age);
  }

  // Finalize SQL statement
  sqlite3_finalize(stmt);

  // Close database connection
  sqlite3_close(db);

  return 0;
}