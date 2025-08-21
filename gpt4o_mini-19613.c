//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define MAX_QUERY_LENGTH 512

void create_table(sqlite3 *db) {
    char *err_msg = 0;
    const char *sql = "CREATE TABLE IF NOT EXISTS Employees(Id INTEGER PRIMARY KEY, Name TEXT, Age INTEGER, Department TEXT);";

    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

void insert_employee(sqlite3 *db, const char *name, int age, const char *department) {
    char *err_msg = 0;
    char sql[MAX_QUERY_LENGTH];

    snprintf(sql, sizeof(sql), "INSERT INTO Employees(Name, Age, Department) VALUES('%s', %d, '%s');", name, age, department);

    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

int print_employee(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

void query_employees(sqlite3 *db, const char *department_filter) {
    char *err_msg = 0;
    char sql[MAX_QUERY_LENGTH];
    snprintf(sql, sizeof(sql), "SELECT * FROM Employees WHERE Department='%s';", department_filter);

    if (sqlite3_exec(db, sql, print_employee, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

void cleanup(sqlite3 *db) {
    sqlite3_close(db);
}

int main() {
    sqlite3 *db;

    // Open a database connection
    if (sqlite3_open("company.db", &db) != SQLITE_OK) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    create_table(db);

    // Inserting sample employee data
    insert_employee(db, "Alice Johnson", 30, "HR");
    insert_employee(db, "Bob Smith", 24, "IT");
    insert_employee(db, "Charlie Brown", 28, "Finance");
    insert_employee(db, "Daisy Duck", 22, "IT");
    insert_employee(db, "Ethan Hunt", 35, "HR");

    // Query employees in IT department
    printf("Employees in IT department:\n");
    query_employees(db, "IT");

    // Query employees in HR department
    printf("Employees in HR department:\n");
    query_employees(db, "HR");

    // Cleanup and close the connection
    cleanup(db);

    return 0;
}