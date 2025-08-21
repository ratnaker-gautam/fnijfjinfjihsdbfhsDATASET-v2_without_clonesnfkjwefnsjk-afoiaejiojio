//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

void create_table(sqlite3 *db) {
    char *err_msg = 0;
    const char *sql = "CREATE TABLE IF NOT EXISTS Employees("  \
                      "ID INT PRIMARY KEY NOT NULL," \
                      "Name TEXT NOT NULL," \
                      "Age INT NOT NULL," \
                      "Department TEXT NOT NULL);";

    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

void insert_data(sqlite3 *db) {
    char *err_msg = 0;
    const char *sql = "INSERT INTO Employees (ID, Name, Age, Department) VALUES " \
                      "(1, 'Alice', 30, 'HR'), " \
                      "(2, 'Bob', 25, 'Engineering'), " \
                      "(3, 'Charlie', 28, 'Finance');";

    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

void select_all(sqlite3 *db) {
    const char *sql = "SELECT * FROM Employees;";
    char *err_msg = 0;

    printf("All Employees:\n");
    if (sqlite3_exec(db, sql, callback, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

void select_by_department(sqlite3 *db, const char *department) {
    char sql[150];
    snprintf(sql, sizeof(sql), "SELECT * FROM Employees WHERE Department='%s';", department);
    char *err_msg = 0;

    printf("Employees in %s Department:\n", department);
    if (sqlite3_exec(db, sql, callback, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

void delete_employee(sqlite3 *db, int id) {
    char sql[150];
    snprintf(sql, sizeof(sql), "DELETE FROM Employees WHERE ID=%d;", id);
    char *err_msg = 0;

    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

int main() {
    sqlite3 *db;
    int exit;

    exit = sqlite3_open("test.db", &db);
    if (exit) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return -1;
    } else {
        fprintf(stderr, "Opened database successfully\n");
    }

    create_table(db);
    insert_data(db);
    select_all(db);
    select_by_department(db, "Engineering");
    
    printf("Deleting employee with ID 2...\n");
    delete_employee(db, 2);
    
    select_all(db);
    
    sqlite3_close(db);
    return 0;
}