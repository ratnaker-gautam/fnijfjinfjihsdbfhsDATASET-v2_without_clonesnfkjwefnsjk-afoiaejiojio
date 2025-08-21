//Falcon-180B DATASET v1.0 Category: Database querying ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Callback function to print the query result
static int callback(void *NotUsed, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to execute a SQL query and print the result
void execute_query(sqlite3 *db, const char *sql) {
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_exec(db, sql, callback, 0, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        fprintf(stdout, "SQL executed successfully\n");
    }
}

int main() {
    sqlite3 *db;
    int rc;

    // Open the database
    rc = sqlite3_open("example.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create a table
    const char *sql = "CREATE TABLE IF NOT EXISTS users(" \
                      "id INTEGER PRIMARY KEY AUTOINCREMENT," \
                      "name TEXT NOT NULL," \
                      "email TEXT NOT NULL);";
    execute_query(db, sql);

    // Insert some data
    sql = "INSERT INTO users (name, email) VALUES ('John Doe', 'john@example.com');";
    execute_query(db, sql);

    sql = "INSERT INTO users (name, email) VALUES ('Jane Doe', 'jane@example.com');";
    execute_query(db, sql);

    // Update a record
    sql = "UPDATE users SET email = 'new@example.com' WHERE name = 'John Doe';";
    execute_query(db, sql);

    // Delete a record
    sql = "DELETE FROM users WHERE name = 'Jane Doe';";
    execute_query(db, sql);

    // Query the data
    sql = "SELECT * FROM users;";
    execute_query(db, sql);

    // Close the database
    sqlite3_close(db);

    return 0;
}