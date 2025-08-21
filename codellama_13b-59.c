//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main(int argc, char **argv) {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  char *err_msg = 0;
  int rc;

  // Open database
  rc = sqlite3_open("mydatabase.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Prepare statement
  char *sql = "SELECT * FROM customers WHERE name = ?";
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Bind parameters
  rc = sqlite3_bind_text(stmt, 1, "John Doe", -1, SQLITE_TRANSIENT);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to bind parameter: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Execute statement
  rc = sqlite3_step(stmt);
  if (rc != SQLITE_ROW) {
    fprintf(stderr, "Failed to execute statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Print results
  printf("Customer found:\n");
  printf("  Name: %s\n", sqlite3_column_text(stmt, 0));
  printf("  Address: %s\n", sqlite3_column_text(stmt, 1));
  printf("  Phone: %s\n", sqlite3_column_text(stmt, 2));

  // Finalize statement
  sqlite3_finalize(stmt);

  // Close database
  sqlite3_close(db);

  return 0;
}