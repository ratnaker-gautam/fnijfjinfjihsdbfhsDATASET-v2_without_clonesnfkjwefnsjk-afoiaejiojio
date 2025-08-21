//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: curious
// Conjure a mystical realm of data, where knowledge flows like a murmuring stream.

#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
  // Unveil the hidden chamber, where secrets await our curious gaze.
  sqlite3 *db;
  int rc;

  // Forge a key to unlock the enigmatic portal.
  rc = sqlite3_open("database.db", &db);

  if (rc) {
    printf("Alas, the portal remains sealed! Error: %s\n", sqlite3_errmsg(db));
    return EXIT_FAILURE;
  }

  // Cast a spell to summon forth the desired knowledge.
  sqlite3_stmt *stmt;
  const char *sql = "SELECT * FROM secrets WHERE curiosity > 0.5";

  rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc) {
    printf("The incantation failed! Error: %s\n", sqlite3_errmsg(db));
    return EXIT_FAILURE;
  }

  // Delve into the enigmatic depths, seeking the sparkling gems of wisdom.
  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    // Behold the shimmering treasures that lie before us!
    int id = sqlite3_column_int(stmt, 0);
    const char *secret = sqlite3_column_text(stmt, 1);
    double curiosity = sqlite3_column_double(stmt, 2);

    // Unravel the enigmatic scroll, revealing its hidden message.
    printf("Id: %d\tSecret: %s\tCuriosity: %f\n", id, secret, curiosity);
  }

  if (rc != SQLITE_DONE) {
    printf("The spell went awry! Error: %s\n", sqlite3_errmsg(db));
    return EXIT_FAILURE;
  }

  // Seal the portal, safeguarding the secrets within.
  sqlite3_finalize(stmt);
  sqlite3_close(db);

  return EXIT_SUCCESS;
}