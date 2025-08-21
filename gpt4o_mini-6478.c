//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_QUERY_LENGTH 256

// Function to handle SQLite errors
void handle_error(int rc, sqlite3 *db){
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
}

// Function to execute a query that does not return data (INSERT, UPDATE, DELETE)
void execute_non_query(sqlite3 *db, const char *sql) {
    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    handle_error(rc, db);
    printf("Query executed successfully: %s\n", sql);
}

// Callback function to display results of the SELECT query
static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to execute a query that returns data (SELECT)
void execute_query(sqlite3 *db, const char *sql) {
    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql, callback, 0, &errMsg);
    handle_error(rc, db);
}

void create_table(sqlite3 *db) {
    const char *sql = 
        "CREATE TABLE IF NOT EXISTS Students ("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "Name TEXT NOT NULL,"
        "Age INTEGER NOT NULL,"
        "Major TEXT NOT NULL);";
    execute_non_query(db, sql);
}

void insert_student(sqlite3 *db, const char *name, int age, const char *major) {
    char sql[MAX_QUERY_LENGTH];
    snprintf(sql, sizeof(sql), "INSERT INTO Students (Name, Age, Major) VALUES ('%s', %d, '%s');", name, age, major);
    execute_non_query(db, sql);
}

void display_all_students(sqlite3 *db) {
    const char *sql = "SELECT * FROM Students;";
    execute_query(db, sql);
}

void delete_student(sqlite3 *db, int id) {
    char sql[MAX_QUERY_LENGTH];
    snprintf(sql, sizeof(sql), "DELETE FROM Students WHERE ID = %d;", id);
    execute_non_query(db, sql);
}

void update_student(sqlite3 *db, int id, const char *name, int age, const char *major) {
    char sql[MAX_QUERY_LENGTH];
    snprintf(sql, sizeof(sql), "UPDATE Students SET Name = '%s', Age = %d, Major = '%s' WHERE ID = %d;", name, age, major, id);
    execute_non_query(db, sql);
}

int main() {
    sqlite3 *db;
    int rc = sqlite3_open("school.db", &db);
    handle_error(rc, db);

    create_table(db);

    // Insert students
    insert_student(db, "Alice", 20, "Computer Science");
    insert_student(db, "Bob", 21, "Mathematics");
    insert_student(db, "Charlie", 22, "Physics");

    printf("All students:\n");
    display_all_students(db);

    // Update a student's information
    update_student(db, 1, "Alice Smith", 21, "Software Engineering");
    printf("After update:\n");
    display_all_students(db);

    // Delete a student
    delete_student(db, 2);
    printf("After deletion:\n");
    display_all_students(db);

    sqlite3_close(db);
    return 0;
}