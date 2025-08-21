//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function to execute SQL queries
int execute_sql(sqlite3 *db, const char *sql) {
    char *error_message = NULL;
    int rc;

    rc = sqlite3_exec(db, sql, 0, 0, &error_message);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL Error: %s\n", error_message);
        sqlite3_free(error_message);
        return rc;
    }
    return SQLITE_OK;
}

// Callback function to display query results
static int callback(void *data, int argc, char **argv, char **azColName) {
    printf("%s: ", (const char *)data);
    for (int i = 0; i < argc; i++) {
        printf("%s = %s ", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Main function
int main(int argc, char **argv) {
    sqlite3 *db;
    char *error_message = 0;
    int rc;

    // Open the SQLite database
    rc = sqlite3_open("example.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Create a new table
    const char *create_table_sql = "CREATE TABLE IF NOT EXISTS Users("
                                    "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                                    "Name TEXT NOT NULL, "
                                    "Age INTEGER NOT NULL);";
    if (execute_sql(db, create_table_sql) != SQLITE_OK) {
        sqlite3_close(db);
        return EXIT_FAILURE;
    }

    // Insert some data
    const char *insert_sql = "INSERT INTO Users (Name, Age) VALUES "
                             "('Alice', 30), "
                             "('Bob', 25), "
                             "('Charlie', 35);";
    if (execute_sql(db, insert_sql) != SQLITE_OK) {
        sqlite3_close(db);
        return EXIT_FAILURE;
    }

    // Query data from the table
    const char *select_sql = "SELECT * FROM Users;";
    const char *key = "User Data";
    rc = sqlite3_exec(db, select_sql, callback, (void *)key, &error_message);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL Error: %s\n", error_message);
        sqlite3_free(error_message);
        sqlite3_close(db);
        return EXIT_FAILURE;
    }

    // Update data in the table
    const char *update_sql = "UPDATE Users SET Age = 28 WHERE Name = 'Bob';";
    if (execute_sql(db, update_sql) != SQLITE_OK) {
        sqlite3_close(db);
        return EXIT_FAILURE;
    }

    // Delete a user from the table
    const char *delete_sql = "DELETE FROM Users WHERE Name = 'Alice';";
    if (execute_sql(db, delete_sql) != SQLITE_OK) {
        sqlite3_close(db);
        return EXIT_FAILURE;
    }

    // Re-query data to see the changes
    printf("\nUpdated User Data:\n");
    rc = sqlite3_exec(db, select_sql, callback, (void *)key, &error_message);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL Error: %s\n", error_message);
        sqlite3_free(error_message);
    }

    // Close the database connection
    sqlite3_close(db);
    return EXIT_SUCCESS;
}