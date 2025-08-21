//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sqlite3.h>

#define MAX_QUERY_SIZE 256

static const char *query = "SELECT * FROM table";
static char buffer[MAX_QUERY_SIZE];
static char sql[MAX_QUERY_SIZE];
static int num_rows = 0;
static int num_cols = 0;
static char **row = NULL;
static sqlite3 *db;

void usage(char *prog) {
  fprintf(stderr, "Usage: %s [database]\n", prog);
  exit(1);
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    usage(argv[0]);
  }

  char *dbname = argv[1];
  if (!dbname) {
    dbname = ":memory:";
  }

  if (sqlite3_open(dbname, &db)!= SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    exit(1);
  }

  sqlite3_exec(db, "CREATE TABLE table (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)", NULL, NULL, NULL);

  if (sqlite3_exec(db, "INSERT INTO table VALUES (1, 'John Doe', 30)", NULL, NULL, NULL)!= SQLITE_OK) {
    fprintf(stderr, "Error inserting row: %s\n", sqlite3_errmsg(db));
    exit(1);
  }

  if (sqlite3_exec(db, "INSERT INTO table VALUES (2, 'Jane Doe', 28)", NULL, NULL, NULL)!= SQLITE_OK) {
    fprintf(stderr, "Error inserting row: %s\n", sqlite3_errmsg(db));
    exit(1);
  }

  if (sqlite3_exec(db, "INSERT INTO table VALUES (3, 'Jim Smith', 35)", NULL, NULL, NULL)!= SQLITE_OK) {
    fprintf(stderr, "Error inserting row: %s\n", sqlite3_errmsg(db));
    exit(1);
  }

  snprintf(sql, sizeof(sql), "SELECT * FROM table");
  sqlite3_prepare_v2(db, sql, sizeof(sql), &row, NULL);
  num_rows = sqlite3_step(row) == SQLITE_ROW;

  if (num_rows == 0) {
    fprintf(stderr, "Error executing query: %s\n", sqlite3_errmsg(db));
    exit(1);
  }

  for (int i = 0; i < num_rows; i++) {
    for (int j = 0; j < num_cols; j++) {
      printf("%s", row[j][i]);
      if (j < num_cols - 1) {
        printf(", ");
      }
    }
    printf("\n");
  }

  sqlite3_finalize(row);
  sqlite3_close(db);
  return 0;
}