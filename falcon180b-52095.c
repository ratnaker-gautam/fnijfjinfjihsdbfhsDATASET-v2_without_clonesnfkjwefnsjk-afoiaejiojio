//Falcon-180B DATASET v1.0 Category: Database querying ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sqlite3.h>

// Function to execute SQL queries
int execute_query(sqlite3 *db, char *sql) {
    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);

    if (rc!= SQLITE_OK) {
        printf("Error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Query executed successfully\n");
    }

    return rc;
}

// Function to display query results
int display_results(sqlite3 *db) {
    int rc;
    char *sql = "SELECT * FROM Users;";
    rc = execute_query(db, sql);

    if (rc == SQLITE_OK) {
        while ((rc = sqlite3_step(db)) == SQLITE_ROW) {
            int id = sqlite3_column_int(db, 0);
            char *name = (char *) sqlite3_column_text(db, 1);
            char *email = (char *) sqlite3_column_text(db, 2);

            printf("ID: %d\nName: %s\nEmail: %s\n", id, name, email);
        }
    }

    return rc;
}

int main() {
    sqlite3 *db;
    int rc;

    // Open database
    rc = sqlite3_open("test.db", &db);

    if (rc) {
        printf("Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create table
    char *sql = "CREATE TABLE IF NOT EXISTS Users (id INTEGER PRIMARY KEY, name TEXT, email TEXT);";
    rc = execute_query(db, sql);

    // Insert data
    sql = "INSERT INTO Users (id, name, email) VALUES (1, 'John Doe', 'johndoe@example.com');";
    rc = execute_query(db, sql);

    // Display results
    rc = display_results(db);

    // Close database
    sqlite3_close(db);

    return 0;
}