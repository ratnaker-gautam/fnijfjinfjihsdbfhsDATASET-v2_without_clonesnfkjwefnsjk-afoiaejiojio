//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_QUERY_LENGTH 256

// Function to execute SQL queries
int execute_query(sqlite3 *db, const char *sql) {
    char *errMsg;
    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        return -1;
    }

    return 0;
}

// Callback function to display results from SELECT queries
static int callback(void *data, int argc, char **argv, char **azColName) {
    printf("%s: ", (const char *)data);
    for (int i = 0; i < argc; i++) {
        printf("%s = %s ", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to open a database connection
int open_database(const char *filename, sqlite3 **db) {
    int rc = sqlite3_open(filename, db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(*db));
        return rc;
    }
    return SQLITE_OK;
}

// Function to create a sample table
void create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS Employee("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                      "Name TEXT NOT NULL, "
                      "Age INT NOT NULL, "
                      "Salary REAL NOT NULL);";
    execute_query(db, sql);
}

// Function to insert data into the Employee table
void insert_employee(sqlite3 *db, const char *name, int age, double salary) {
    char sql[MAX_QUERY_LENGTH];
    snprintf(sql, sizeof(sql), "INSERT INTO Employee (Name, Age, Salary) VALUES ('%s', %d, %.2f);", name, age, salary);
    execute_query(db, sql);
}

// Function to retrieve and display all employees
void display_employees(sqlite3 *db) {
    const char *sql = "SELECT * FROM Employee;";
    char *errMsg;
    int rc;

    rc = sqlite3_exec(db, sql, callback, (void *)"Query Result", &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

// Function to close the database connection
void close_database(sqlite3 *db) {
    sqlite3_close(db);
}

int main() {
    sqlite3 *db;
    int rc;

    // Open the database
    rc = open_database("employee.db", &db);
    if (rc != SQLITE_OK) {
        return 1;
    }

    // Create the Employee table
    create_table(db);

    // Insert sample data
    insert_employee(db, "Alice", 30, 60000.50);
    insert_employee(db, "Bob", 45, 80000.75);
    insert_employee(db, "Charlie", 25, 50000.00);
    insert_employee(db, "Diana", 35, 70000.25);

    // Display employees
    printf("Employees List:\n");
    display_employees(db);

    // Close the database
    close_database(db);
    
    return 0;
}