//MISTRAL-7B DATASET v1.0 Category: Database Indexing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

typedef struct {
  char Column1[50];
  char Column2[50];
  char Column3[50];
} MysteryRecord;

int main(void) {
  sqlite3 *db;
  int rc;
  MysteryRecord record;

  rc = sqlite3_open("MysteryDB.db", &db);
  if (rc) {
    fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  rc = sqlite3_exec(db,
    "CREATE TABLE MysteryTable ("
    "Column1 TEXT,"
    "Column2 TEXT,"
    "Column3 TEXT,"
    "PRIMARY KEY (Column1, Column2)"
    ");",
    0, 0, 0);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  memset(&record, 0, sizeof(MysteryRecord));
  strcpy(record.Column1, "Apple");
  strcpy(record.Column2, "Orange");

  rc = sqlite3_exec(db,
    "INSERT INTO MysteryTable VALUES ("
    "'%s', '%s', NULL)",
    record.Column1, record.Column2, 0);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  sqlite3_close(db);

  printf("Record added successfully!\n");

  return 0;
}