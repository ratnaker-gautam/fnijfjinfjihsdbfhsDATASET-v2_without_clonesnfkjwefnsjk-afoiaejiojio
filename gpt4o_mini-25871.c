//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Callback function to display query results
static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to execute a SQL statement
void executeSQL(sqlite3 *db, const char *sql) {
    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql, callback, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

int main() {
    sqlite3 *db;
    int rc;

    // Open the database (creates the database if it does not exist)
    rc = sqlite3_open("test.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    } else {
        fprintf(stdout, "Opened database successfully\n");
    }

    // Create a table
    const char *createTableSQL = 
        "CREATE TABLE IF NOT EXISTS Employee("  \
        "ID INT PRIMARY KEY NOT NULL," \
        "Name TEXT NOT NULL," \
        "Salary REAL NOT NULL);";
    executeSQL(db, createTableSQL);

    // Insert some data
    const char *insertSQL = 
        "INSERT INTO Employee (ID, Name, Salary) VALUES (1, 'Alice', 50000.00);"
        "INSERT INTO Employee (ID, Name, Salary) VALUES (2, 'Bob', 60000.00);"
        "INSERT INTO Employee (ID, Name, Salary) VALUES (3, 'Charlie', 70000.00);";
    executeSQL(db, insertSQL);

    // Query the data
    const char *selectSQL = "SELECT * FROM Employee;";
    printf("Querying all employees:\n");
    executeSQL(db, selectSQL);

    // Update a record
    const char *updateSQL = "UPDATE Employee SET Salary = 65000.00 WHERE Name = 'Bob';";
    executeSQL(db, updateSQL);

    // Query again to see the updated salary
    printf("Querying all employees after update:\n");
    executeSQL(db, selectSQL);

    // Delete a record
    const char *deleteSQL = "DELETE FROM Employee WHERE ID = 1;";
    executeSQL(db, deleteSQL);

    // Final query to see the remaining employees
    printf("Querying all employees after deletion:\n");
    executeSQL(db, selectSQL);

    // Close the database
    sqlite3_close(db);
    return EXIT_SUCCESS;
}