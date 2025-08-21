//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

void show_error(const char* msg, sqlite3* db) {
    printf("Error: %s! SQLite Error: %s\n", msg, sqlite3_errmsg(db));
}

void create_table(sqlite3* db) {
    const char* sql_create_table = 
        "CREATE TABLE IF NOT EXISTS Students ("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "Name TEXT NOT NULL,"
        "Grade INTEGER NOT NULL);";
    
    char* errMsg = 0;
    if (sqlite3_exec(db, sql_create_table, 0, 0, &errMsg) != SQLITE_OK) {
        show_error("Failed to create table", db);
        sqlite3_free(errMsg);
    } else {
        printf("Table created successfully!\n");
    }
}

void insert_student(sqlite3* db, const char* name, int grade) {
    char sql_insert[256];
    sprintf(sql_insert, "INSERT INTO Students (Name, Grade) VALUES ('%s', %d);", name, grade);
    
    char* errMsg = 0;
    if (sqlite3_exec(db, sql_insert, 0, 0, &errMsg) != SQLITE_OK) {
        show_error("Failed to insert data", db);
        sqlite3_free(errMsg);
    } else {
        printf("Inserted student: %s with Grade: %d\n", name, grade);
    }
}

void query_students(sqlite3* db) {
    const char* sql_query = "SELECT * FROM Students;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql_query, -1, &stmt, 0) != SQLITE_OK) {
        show_error("Failed to prepare statement", db);
        return;
    }

    printf("Student Records:\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char* name = sqlite3_column_text(stmt, 1);
        int grade = sqlite3_column_int(stmt, 2);
        printf("ID: %d, Name: %s, Grade: %d\n", id, name, grade);
    }

    sqlite3_finalize(stmt);
}

void close_database(sqlite3* db) {
    sqlite3_close(db);
    printf("Database connection closed.\n");
}

int main() {
    sqlite3* db;

    int exit_code = sqlite3_open("students.db", &db);
    if (exit_code) {
        show_error("Cannot open database", db);
        return exit_code;
    } else {
        printf("Database opened successfully!\n");
    }

    create_table(db);
    insert_student(db, "Alice", 90);
    insert_student(db, "Bob", 85);
    insert_student(db, "Charlie", 88);

    query_students(db);
    close_database(db);

    return 0;
}