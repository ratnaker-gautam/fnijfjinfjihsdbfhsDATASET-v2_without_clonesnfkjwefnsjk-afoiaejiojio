//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

typedef struct {
  char name[50];
  int age;
  float height;
} person;

int callback(void *NotUsed, int argc, char **argv, char **azColName) {
  int i;
  for (i = 0; i < argc; i++) {
    printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
  }
  printf("\n");
  return 0;
}

int main(int argc, char **argv) {
  sqlite3 *db;
  int rc;
  person p[10];

  if (argc != 2) {
    printf("Usage: %s DATABASE_FILE\n", argv[0]);
    return 1;
  }

  rc = sqlite3_open(argv[1], &db);
  if (rc) {
    fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Create table if not exists
  char create_table[100] = {0};
  sprintf(create_table, "CREATE TABLE IF NOT EXISTS PEOPLE (%s INTEGER PRIMARY KEY AUTOINCREMENT, %s TEXT, %s INTEGER, %s REAL)", "name", "age", "height");
  rc = sqlite3_exec(db, create_table, callback, 0, 0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  // Insert some data
  int i;
  for (i = 0; i < 10; i++) {
    person *pd = &p[i];
    strcpy(pd->name, "Person");
    pd->age = i * 2;
    pd->height = i * 1.5;

    char insert[150];
    sprintf(insert, "INSERT INTO PEOPLE (name, age, height) VALUES ('%s', %d, %f)", pd->name, pd->age, pd->height);
    rc = sqlite3_exec(db, insert, callback, 0, 0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
      sqlite3_close(db);
      return 1;
    }
  }

  // Query data
  char select[100] = {0};
  sprintf(select, "SELECT * FROM PEOPLE");
  rc = sqlite3_exec(db, select, callback, 0, 0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  sqlite3_close(db);
  return 0;
}