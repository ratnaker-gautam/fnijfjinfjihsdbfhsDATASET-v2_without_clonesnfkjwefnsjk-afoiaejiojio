//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

static void usage(char *progname) {
  fprintf(stderr, "Usage: %s database query\n", progname);
  exit(EXIT_FAILURE);
}

static void print_results(sqlite3 *db, sqlite3_stmt *stmt) {
  int cols = sqlite3_column_count(stmt);
  int i;

  while (sqlite3_step(stmt) == SQLITE_ROW) {
    for (i = 0; i < cols; i++) {
      printf("%s\t", sqlite3_column_text(stmt, i));
    }
    printf("\n");
  }
}

int main(int argc, char *argv[]) {
  sqlite3 *db;
  sqlite3_stmt *stmt;
  char *zErrMsg = 0;
  int rc;

  if (argc < 3) {
    usage(argv[0]);
  }

  rc = sqlite3_open(argv[1], &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(EXIT_FAILURE);
  }

  rc = sqlite3_prepare_v2(db, argv[2], -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Can't prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(EXIT_FAILURE);
  }

  print_results(db, stmt);

  sqlite3_finalize(stmt);
  sqlite3_close(db);

  return EXIT_SUCCESS;
}