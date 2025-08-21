//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: retro
/* Welcome to the Realm of Retro Database Queries! */

#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Our trusty database handle, ready to conquer data realms
sqlite3 *db;

// A magical function to open the gates to our database
int open_database(const char *path) {
  int rc = sqlite3_open(path, &db);
  if (rc != SQLITE_OK) {
    // Alas, the database remains sealed!
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    return 1;
  }
  return 0;
}

// Prepare a statement, our mighty steed for data retrieval
sqlite3_stmt *prepare_statement(const char *sql) {
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  if (rc != SQLITE_OK) {
    // Woe betide, the statement could not be forged!
    fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return NULL;
  }
  return stmt;
}

// Step into the statement, unlocking its secrets
int step_statement(sqlite3_stmt *stmt) {
  int rc = sqlite3_step(stmt);
  if (rc != SQLITE_ROW && rc != SQLITE_DONE) {
    // Alas, the statement stumbled in its quest!
    fprintf(stderr, "Error stepping statement: %s\n", sqlite3_errmsg(db));
    return 1;
  }
  return 0;
}

// Bind a parameter, a mystical pact with the database
int bind_parameter(sqlite3_stmt *stmt, int index, const char *value) {
  int rc = sqlite3_bind_text(stmt, index, value, -1, SQLITE_STATIC);
  if (rc != SQLITE_OK) {
    // Woe is me, the parameter could not be bound!
    fprintf(stderr, "Error binding parameter: %s\n", sqlite3_errmsg(db));
    return 1;
  }
  return 0;
}

// Retrieve a column's value, a treasure trove from the database
const char *get_column_text(sqlite3_stmt *stmt, int index) {
  return (const char *)sqlite3_column_text(stmt, index);
}

// Close the database, bidding farewell to our realm of data
void close_database() {
  sqlite3_close(db);
}

// Now, let us embark on our grand quest for knowledge!

int main(int argc, char *argv[]) {
  if (argc < 2) {
    // Alas, no database path provided! We cannot venture forth.
    fprintf(stderr, "Usage: %s <database_path>\n", argv[0]);
    return 1;
  }

  // Open the database, our gateway to the realm of data
  if (open_database(argv[1])) {
    return 1;
  }

  // Prepare a statement, our valiant steed for data retrieval
  sqlite3_stmt *stmt = prepare_statement("SELECT * FROM heroes WHERE name = ?");
  if (!stmt) {
    return 1;
  }

  // Bind a parameter, a mystic pact with the database
  if (bind_parameter(stmt, 1, "Sir Lancelot")) {
    return 1;
  }

  // Step into the statement, unlocking its secrets
  if (step_statement(stmt)) {
    return 1;
  }

  // Retrieve the hero's name, a glorious trophy from the database
  const char *name = get_column_text(stmt, 0);
  if (!name) {
    return 1;
  }

  // Print the hero's name, a triumph of our quest!
  printf("Behold! The valiant hero: %s\n", name);

  // Close the statement, bidding farewell to our intrepid steed
  sqlite3_finalize(stmt);

  // Close the database, sealing the gateway to the realm of data
  close_database();

  return 0;
}