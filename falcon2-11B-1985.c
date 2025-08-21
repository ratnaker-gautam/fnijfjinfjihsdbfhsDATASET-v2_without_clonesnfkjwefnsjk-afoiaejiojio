//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main(int argc, char *argv[]) {
  // Initialize SQLite3
  sqlite3 *db;
  char *errmsg = 0;
  int rc = sqlite3_open(":memory:", &db);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
    exit(1);
  }

  // Create table
  const char *create_table_query = "CREATE TABLE IF NOT EXISTS records (id INTEGER PRIMARY KEY, name TEXT, age INTEGER);";
  rc = sqlite3_exec(db, create_table_query, NULL, NULL, &errmsg);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "Error creating table: %s\n", errmsg);
    sqlite3_free(errmsg);
    sqlite3_close(db);
    exit(1);
  }

  // Insert a record
  const char *insert_query = "INSERT INTO records VALUES (?,?,?)";
  int rc1 = sqlite3_prepare_v2(db, insert_query, -1, &insert_query, NULL);
  if (rc1!= SQLITE_OK) {
    fprintf(stderr, "Error preparing insert query: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_bind_int(insert_query, 1, 1);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "Error binding id: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(insert_query);
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_bind_text(insert_query, 2, "John", -1, NULL);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "Error binding name: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(insert_query);
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_bind_int(insert_query, 3, 30);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "Error binding age: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(insert_query);
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_step(insert_query);
  if (rc!= SQLITE_DONE) {
    fprintf(stderr, "Error inserting record: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(insert_query);
    sqlite3_close(db);
    exit(1);
  }

  // Retrieve all records
  const char *select_query = "SELECT * FROM records;";
  int rc2 = sqlite3_prepare_v2(db, select_query, -1, &select_query, NULL);
  if (rc2!= SQLITE_OK) {
    fprintf(stderr, "Error preparing select query: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(select_query);
    sqlite3_close(db);
    exit(1);
  }
  while (sqlite3_step(select_query) == SQLITE_ROW) {
    printf("id: %d, name: %s, age: %d\n", sqlite3_column_int(select_query, 0), sqlite3_column_text(select_query, 1), sqlite3_column_int(select_query, 2));
  }
  rc = sqlite3_finalize(select_query);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "Error finalizing select query: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }

  // Update record
  const char *update_query = "UPDATE records SET age =? WHERE id =?";
  int rc3 = sqlite3_prepare_v2(db, update_query, -1, &update_query, NULL);
  if (rc3!= SQLITE_OK) {
    fprintf(stderr, "Error preparing update query: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(update_query);
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_bind_int(update_query, 1, 31);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "Error binding new age: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(update_query);
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_bind_int(update_query, 2, 1);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "Error binding id: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(update_query);
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_step(update_query);
  if (rc!= SQLITE_DONE) {
    fprintf(stderr, "Error updating record: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(update_query);
    sqlite3_close(db);
    exit(1);
  }

  // Delete record
  const char *delete_query = "DELETE FROM records WHERE id =?";
  int rc4 = sqlite3_prepare_v2(db, delete_query, -1, &delete_query, NULL);
  if (rc4!= SQLITE_OK) {
    fprintf(stderr, "Error preparing delete query: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(delete_query);
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_bind_int(delete_query, 1, 1);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "Error binding id: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(delete_query);
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_step(delete_query);
  if (rc!= SQLITE_DONE) {
    fprintf(stderr, "Error deleting record: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(delete_query);
    sqlite3_close(db);
    exit(1);
  }

  // Finalize
  rc = sqlite3_finalize(insert_query);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "Error finalizing insert query: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_finalize(select_query);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "Error finalizing select query: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_finalize(update_query);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "Error finalizing update query: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }
  rc = sqlite3_finalize(delete_query);
  if (rc!= SQLITE_OK) {
    fprintf(stderr, "Error finalizing delete query: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }
  sqlite3_close(db);

  return 0;
}