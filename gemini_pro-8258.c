//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: future-proof
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sqlite3.h>

int main(int argc, char *argv[]) {
  if (argc < 3) {
    fprintf(stderr, "Usage: %s <database> <query>\n", argv[0]);
    return EXIT_FAILURE;
  }

  const char *database = argv[1];
  const char *query = argv[2];

  sqlite3 *db;
  int rc = sqlite3_open(database, &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return EXIT_FAILURE;
  }

  sqlite3_stmt *stmt;
  rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return EXIT_FAILURE;
  }

  int column_count = sqlite3_column_count(stmt);

  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    for (int i = 0; i < column_count; i++) {
      const char *column_name = sqlite3_column_name(stmt, i);
      const unsigned char *column_value = sqlite3_column_text(stmt, i);

      printf("%s: %s\n", column_name, column_value);
    }

    printf("\n");
  }

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Cannot execute statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return EXIT_FAILURE;
  }

  sqlite3_finalize(stmt);
  sqlite3_close(db);

  return EXIT_SUCCESS;
}