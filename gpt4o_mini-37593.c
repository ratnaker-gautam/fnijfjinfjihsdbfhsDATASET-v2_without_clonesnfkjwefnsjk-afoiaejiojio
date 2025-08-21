//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

void create_database(const char *filename) {
    sqlite3 *db;
    char *error_message = 0;

    // Open database
    if (sqlite3_open(filename, &db)) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return;
    }
    
    // Create a table
    const char *sql = "CREATE TABLE IF NOT EXISTS Students("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "Name TEXT NOT NULL,"
                      "Age INTEGER NOT NULL);";
    
    if (sqlite3_exec(db, sql, 0, 0, &error_message) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", error_message);
        sqlite3_free(error_message);
    } else {
        printf("Table created successfully\n");
    }
    
    sqlite3_close(db);
}

void insert_student(const char *filename, const char *name, int age) {
    sqlite3 *db;
    char *error_message = 0;
    char sql[256];

    // Open database
    if (sqlite3_open(filename, &db)) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return;
    }

    // Insert data
    snprintf(sql, sizeof(sql), "INSERT INTO Students (Name, Age) values ('%s', %d);", name, age);
    
    if (sqlite3_exec(db, sql, 0, 0, &error_message) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", error_message);
        sqlite3_free(error_message);
    } else {
        printf("Inserted: %s, Age: %d\n", name, age);
    }
    
    sqlite3_close(db);
}

void query_students(const char *filename) {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    const char *sql = "SELECT ID, Name, Age FROM Students;";
    
    // Open database
    if (sqlite3_open(filename, &db)) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return;
    }

    // Prepare statement
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to fetch data: %s\n", sqlite3_errmsg(db));
        return;
    }

    // Execute the statement
    printf("Students Database:\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        printf("ID: %d, Name: %s, Age: %d\n", id, name, age);
    }

    // Clean up
    sqlite3_finalize(stmt);
    sqlite3_close(db);
}

int main() {
    const char *db_file = "students.db";
    
    // Create database and students table
    create_database(db_file);
    
    // Insert sample students
    insert_student(db_file, "Alice", 20);
    insert_student(db_file, "Bob", 22);
    insert_student(db_file, "Charlie", 23);
    
    // Query and display students
    query_students(db_file);
    
    return 0;
}