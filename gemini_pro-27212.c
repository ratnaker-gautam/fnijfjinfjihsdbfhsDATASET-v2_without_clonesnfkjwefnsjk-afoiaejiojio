//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: artistic
// A journey through the labyrinth of data, where knowledge resides.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Declare the sanctuary of knowledge, the database.
sqlite3 *db;

// Open the gates to wisdom.
int open_database(char *database_path) {
  int rc = sqlite3_open(database_path, &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to open database: %s\n", sqlite3_errmsg(db));
    return -1;
  }
  return 0;
}

// Close the book of knowledge.
void close_database() {
  sqlite3_close(db);
}

// Summon the spirits of wisdom and query the database.
char *query_database(char *query) {
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
    return NULL;
  }

  // Unveil the secrets hidden within the database.
  char *result = malloc(1024);
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Forge the tapestry of wisdom.
    sprintf(result, "%s%s|", result, sqlite3_column_text(stmt, 0));
  }

  // Free the spirits and close the gateway to knowledge.
  sqlite3_finalize(stmt);
  return result;
}

// Paint the tapestry of wisdom upon the canvas.
void print_results(char *results) {
  printf("%s\n", results);
  free(results);
}

// Guide the seeker through the labyrinth.
int main(int argc, char **argv) {
  // Prepare the path to the sanctuary.
  char *database_path = argv[1];

  // Open the gates of knowledge.
  if (open_database(database_path) < 0) {
    return -1;
  }

  // Seek the wisdom within the database.
  char *query = "SELECT * FROM artists WHERE genre='Rock';";
  char *results = query_database(query);

  // Unveil the tapestry of wisdom.
  print_results(results);

  // Close the book of knowledge.
  close_database();

  return 0;
}