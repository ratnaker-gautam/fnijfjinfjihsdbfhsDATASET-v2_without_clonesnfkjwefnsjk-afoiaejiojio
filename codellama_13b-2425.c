//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: detailed
// A unique C Database querying example program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function to create a table in the database
void create_table(sqlite3 *db) {
  char *sql = "CREATE TABLE IF NOT EXISTS students (id INTEGER PRIMARY KEY, name TEXT, age INTEGER, grade INTEGER)";
  char *err_msg = 0;
  int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", err_msg);
    sqlite3_free(err_msg);
    exit(1);
  }
}

// Function to insert a record into the database
void insert_record(sqlite3 *db, int id, char *name, int age, int grade) {
  char *sql = "INSERT INTO students (id, name, age, grade) VALUES (?, ?, ?, ?)";
  sqlite3_stmt *stmt;
  sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  sqlite3_bind_int(stmt, 1, id);
  sqlite3_bind_text(stmt, 2, name, -1, SQLITE_TRANSIENT);
  sqlite3_bind_int(stmt, 3, age);
  sqlite3_bind_int(stmt, 4, grade);
  int rc = sqlite3_step(stmt);
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    exit(1);
  }
  sqlite3_finalize(stmt);
}

// Function to query a record from the database
void query_record(sqlite3 *db, int id) {
  char *sql = "SELECT * FROM students WHERE id = ?";
  sqlite3_stmt *stmt;
  sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  sqlite3_bind_int(stmt, 1, id);
  int rc = sqlite3_step(stmt);
  if (rc == SQLITE_ROW) {
    printf("id: %d\n", sqlite3_column_int(stmt, 0));
    printf("name: %s\n", sqlite3_column_text(stmt, 1));
    printf("age: %d\n", sqlite3_column_int(stmt, 2));
    printf("grade: %d\n", sqlite3_column_int(stmt, 3));
  } else {
    fprintf(stderr, "Record not found\n");
  }
  sqlite3_finalize(stmt);
}

// Function to update a record in the database
void update_record(sqlite3 *db, int id, char *name, int age, int grade) {
  char *sql = "UPDATE students SET name = ?, age = ?, grade = ? WHERE id = ?";
  sqlite3_stmt *stmt;
  sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  sqlite3_bind_text(stmt, 1, name, -1, SQLITE_TRANSIENT);
  sqlite3_bind_int(stmt, 2, age);
  sqlite3_bind_int(stmt, 3, grade);
  sqlite3_bind_int(stmt, 4, id);
  int rc = sqlite3_step(stmt);
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    exit(1);
  }
  sqlite3_finalize(stmt);
}

// Function to delete a record from the database
void delete_record(sqlite3 *db, int id) {
  char *sql = "DELETE FROM students WHERE id = ?";
  sqlite3_stmt *stmt;
  sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  sqlite3_bind_int(stmt, 1, id);
  int rc = sqlite3_step(stmt);
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    exit(1);
  }
  sqlite3_finalize(stmt);
}

int main(int argc, char **argv) {
  // Open the database
  sqlite3 *db;
  int rc = sqlite3_open("students.db", &db);
  if (rc) {
    fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(1);
  }

  // Create the table
  create_table(db);

  // Insert a record
  insert_record(db, 1, "John Doe", 25, 90);

  // Query a record
  query_record(db, 1);

  // Update a record
  update_record(db, 1, "Jane Doe", 26, 95);

  // Query a record
  query_record(db, 1);

  // Delete a record
  delete_record(db, 1);

  // Query a record
  query_record(db, 1);

  // Close the database
  sqlite3_close(db);

  return 0;
}