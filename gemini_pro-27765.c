//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main() {
  // Get ready for some thrilling database action!
  sqlite3 *db;
  char *zErrMsg = 0;
  int rc;

  // Open the database file. Prepare for excitement!
  rc = sqlite3_open("chinook.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Oops! Couldn't open the database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Get ready for the grand finale: executing a query!
  char *sql = "SELECT * FROM artists;";
  sqlite3_stmt *stmt;

  // Prepare the query. It's like setting the stage for a show!
  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Oh no! Couldn't prepare the query: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;
  }

  // Step through the results. It's like watching a breathtaking performance!
  printf("Here we go! The electrifying results:\n");
  int count = 0;
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    count++;
    int id = sqlite3_column_int(stmt, 0);
    char *name = (char *)sqlite3_column_text(stmt, 1);

    // Announce the results with flair!
    printf("Artist #%d: %s\n", id, name);
  }

  // Wrap up the show!
  sqlite3_finalize(stmt);
  printf("\nThat's all, folks! %d artists were revealed!\n", count);

  // Close the database connection. Applause and curtain calls!
  sqlite3_close(db);
  return 0;
}