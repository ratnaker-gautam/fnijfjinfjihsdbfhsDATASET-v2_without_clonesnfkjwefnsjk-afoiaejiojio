//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DATABASE "test.db"

void create_table(sqlite3 *db) {
    char *errMsg = 0;
    const char *sql = "CREATE TABLE IF NOT EXISTS Employees("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "Name TEXT NOT NULL,"
                      "Age INTEGER NOT NULL,"
                      "Department TEXT NOT NULL);";

    if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

void insert_employee(sqlite3 *db, const char *name, int age, const char *department) {
    char *errMsg = 0;
    char sql[256];
    snprintf(sql, sizeof(sql), "INSERT INTO Employees (Name, Age, Department) VALUES ('%s', %d, '%s');", name, age, department);

    if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Employee inserted successfully: %s, %d, %s\n", name, age, department);
    }
}

void query_employees(sqlite3 *db) {
    const char *sql = "SELECT * FROM Employees;";
    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to fetch data: %s\n", sqlite3_errmsg(db));
        return;
    }

    printf("\n--- Employee List ---\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        const unsigned char *department = sqlite3_column_text(stmt, 3);
        printf("ID: %d | Name: %s | Age: %d | Department: %s\n", id, name, age, department);
    }
    sqlite3_finalize(stmt);
}

void delete_employee(sqlite3 *db, int id) {
    char *errMsg = 0;
    char sql[100];
    snprintf(sql, sizeof(sql), "DELETE FROM Employees WHERE ID = %d;", id);

    if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Deleted employee with ID: %d\n", id);
    }
}

int main() {
    void (*function_handlers[])(sqlite3 *) = {create_table, query_employees, insert_employee, delete_employee};
    
    sqlite3 *db;
    int rc = sqlite3_open(DATABASE, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return(0);
    }

    // Create the table
    function_handlers[0](db);
    
    // Insert sample employees
    insert_employee(db, "Alice", 30, "HR");
    insert_employee(db, "Bob", 40, "Engineering");
    insert_employee(db, "Charlie", 25, "Marketing");

    // Query employees
    function_handlers[1](db);
    
    // Delete an employee by ID
    delete_employee(db, 2);
    
    // Query employees again
    function_handlers[1](db);
    
    // Close the database
    sqlite3_close(db);
    return 0;
}