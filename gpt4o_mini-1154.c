//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define DB_NAME "company.db"

void handleError(int rc, sqlite3 *db);
void createTable(sqlite3 *db);
void insertEmployee(sqlite3 *db, const char *name, int age, const char *department);
void queryEmployees(sqlite3 *db);
void cleanup(sqlite3 *db);

int main() {
    sqlite3 *db;

    // Open database
    int rc = sqlite3_open(DB_NAME, &db);
    handleError(rc, db);

    // Create table
    createTable(db);

    // Insert example employees
    insertEmployee(db, "Alice Johnson", 30, "Marketing");
    insertEmployee(db, "Bob Smith", 28, "Sales");
    insertEmployee(db, "Charlie Brown", 35, "Development");
    
    // Query and display employees
    queryEmployees(db);

    // Cleanup and close database
    cleanup(db);
    return 0;
}

void handleError(int rc, sqlite3 *db) {
    if (rc) {
        fprintf(stderr, "SQLite Error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
}

void createTable(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS employees ("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                      "name TEXT NOT NULL, "
                      "age INTEGER NOT NULL, "
                      "department TEXT NOT NULL);";

    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Table created successfully.\n");
    }
}

void insertEmployee(sqlite3 *db, const char *name, int age, const char *department) {
    const char *sql = "INSERT INTO employees (name, age, department) VALUES (?, ?, ?);";
    
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    handleError(rc, db);

    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, age);
    sqlite3_bind_text(stmt, 3, department, -1, SQLITE_STATIC);

    rc = sqlite3_step(stmt);
    handleError(rc, db);

    sqlite3_finalize(stmt);
    printf("Inserted employee: %s, Age: %d, Department: %s\n", name, age, department);
}

void queryEmployees(sqlite3 *db) {
    const char *sql = "SELECT * FROM employees;";
    sqlite3_stmt *stmt;

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    handleError(rc, db);

    printf("\nEmployee Records:\n");
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char *name = (const char *)sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        const char *department = (const char *)sqlite3_column_text(stmt, 3);

        printf("ID: %d, Name: %s, Age: %d, Department: %s\n", id, name, age, department);
    }

    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Failed to fetch data: %s\n", sqlite3_errmsg(db));
    }

    sqlite3_finalize(stmt);
}

void cleanup(sqlite3 *db) {
    sqlite3_close(db);
    printf("Database closed successfully.\n");
}