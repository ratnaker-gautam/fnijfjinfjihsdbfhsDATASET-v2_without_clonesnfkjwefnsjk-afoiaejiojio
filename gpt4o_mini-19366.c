//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

#define DB_NAME "company.db"

// Function to create the database and table
void create_database(sqlite3 *db) {
    char *err_msg = 0;
    const char *sql = 
        "CREATE TABLE IF NOT EXISTS Employees(Id INTEGER PRIMARY KEY, Name TEXT, JobTitle TEXT);"
        "INSERT INTO Employees (Name, JobTitle) VALUES ('Alice', 'Developer');"
        "INSERT INTO Employees (Name, JobTitle) VALUES ('Bob', 'Manager');"
        "INSERT INTO Employees (Name, JobTitle) VALUES ('Charlie', 'Developer');"
        "INSERT INTO Employees (Name, JobTitle) VALUES ('Diana', 'Analyst');";

    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

// Recursive function to query employees by name
void query_by_name(sqlite3 *db, const char *name) {
    sqlite3_stmt *stmt;
    char sql[256];

    snprintf(sql, sizeof(sql), "SELECT * FROM Employees WHERE Name LIKE '%%%s%%';", name);

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to fetch data: %s\n", sqlite3_errmsg(db));
        return;
    }

    printf("Employees matching the name '%s':\n", name);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char *emp_name = (const char *)sqlite3_column_text(stmt, 1);
        const char *job_title = (const char *)sqlite3_column_text(stmt, 2);
        printf("ID: %d, Name: %s, Job Title: %s\n", id, emp_name, job_title);
    }
    sqlite3_finalize(stmt);

    // Ask for another name to search
    char new_name[100];
    printf("Enter another name to search (or type 'exit' to quit): ");
    if (fgets(new_name, sizeof(new_name), stdin) != NULL) {
        new_name[strcspn(new_name, "\n")] = '\0';  // Remove newline character
        if (strcmp(new_name, "exit") != 0) {
            query_by_name(db, new_name);  // Recursive call
        }
    }
}

// Main function
int main() {
    sqlite3 *db;

    // Open database
    if (sqlite3_open(DB_NAME, &db) != SQLITE_OK) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create database and populate data
    create_database(db);

    // Start querying by name
    char name[100];
    printf("Enter a name to search (or type 'exit' to quit): ");
    if (fgets(name, sizeof(name), stdin) != NULL) {
        name[strcspn(name, "\n")] = '\0';  // Remove newline character
        if (strcmp(name, "exit") != 0) {
            query_by_name(db, name);  // Start the recursive query function
        }
    }

    // Close database
    sqlite3_close(db);
    return 0;
}