//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_QUERY_LEN 1024
#define MAX_ROWS 100
#define MAX_COLS 10

// Function: print_error
// Purpose: Prints a SQLite error message
void print_error(const char *msg, sqlite3 *db) {
    fprintf(stderr, "%s: %s\n", msg, sqlite3_errmsg(db));
}

// Function: query_database
// Purpose: Executes a SQL query and retrieves data
void query_database(sqlite3 *db, const char *sql) {
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        print_error("Failed to prepare SQL statement", db);
        return;
    }

    int col_count = sqlite3_column_count(stmt);
    printf("Query Results:\n");

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        for (int i = 0; i < col_count; i++) {
            const char *value = (const char *)sqlite3_column_text(stmt, i);
            printf("%s ", value ? value : "NULL");
        }
        printf("\n");
    }
    sqlite3_finalize(stmt);
}

// Function: create_table
// Purpose: Creates a new table named 'students'
void create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS students (id INTEGER PRIMARY KEY, name TEXT NOT NULL, age INT);";
    char *err_msg = 0;
    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        print_error("Failed to create table", db);
        sqlite3_free(err_msg);
    } else {
        printf("Table students created or already exists.\n");
    }
}

// Function: insert_student
// Purpose: Inserts a new student into the 'students' table
void insert_student(sqlite3 *db, const char *name, int age) {
    char sql[MAX_QUERY_LEN];
    snprintf(sql, sizeof(sql), "INSERT INTO students (name, age) VALUES ('%s', %d);", name, age);
    
    char *err_msg = 0;
    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        print_error("Failed to insert student", db);
        sqlite3_free(err_msg);
    } else {
        printf("Inserted student: %s, age: %d\n", name, age);
    }
}

// Function: display_students
// Purpose: Displays all students in the 'students' table
void display_students(sqlite3 *db) {
    const char *sql = "SELECT * FROM students;";
    query_database(db, sql);
}

// Main function
int main() {
    sqlite3 *db;

    // Open or create database
    if (sqlite3_open("school.db", &db) != SQLITE_OK) {
        print_error("Can't open database", db);
        return EXIT_FAILURE;
    }

    // Create table 
    create_table(db);

    // Insert sample students
    insert_student(db, "Alice", 22);
    insert_student(db, "Bob", 23);
    insert_student(db, "Charlie", 21);

    // Display students
    display_students(db);

    // Begin mind-bending experience!
    printf("\n--- Mind-Bending Query Time! ---\n");
    const char *sql_mind_bend = "SELECT name, age FROM students WHERE age > 21 ORDER BY age DESC;";
    query_database(db, sql_mind_bend);

    // Close database
    sqlite3_close(db);

    return EXIT_SUCCESS;
}