//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define DATABASE_FILE "my_database.db"
#define TABLE_NAME "my_table"

// Callback function for SQLite3_exec()
static int callback(void *data, int argc, char **argv, char **azColName) {
    int i;
    fprintf(stdout, "%s: ", (char *)data);
    for (i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    // Open the database
    rc = sqlite3_open(DATABASE_FILE, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create the table
    char *sql = "CREATE TABLE IF NOT EXISTS " TABLE_NAME " (id INTEGER PRIMARY KEY, name TEXT, age INTEGER);";
    rc = sqlite3_exec(db, sql, callback, "Create table", &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot create table: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return 1;
    }

    // Insert some data into the table
    sql = "INSERT INTO " TABLE_NAME " (name, age) VALUES ('John', 30), ('Mary', 25), ('Bob', 40);";
    rc = sqlite3_exec(db, sql, callback, "Insert data", &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot insert data: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return 1;
    }

    // Query the database
    sql = "SELECT * FROM " TABLE_NAME " WHERE age > 30;";
    rc = sqlite3_exec(db, sql, callback, "Query data", &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot query data: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return 1;
    }

    // Update the database
    sql = "UPDATE " TABLE_NAME " SET age = age + 1 WHERE name = 'John';";
    rc = sqlite3_exec(db, sql, callback, "Update data", &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot update data: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return 1;
    }

    // Delete data from the database
    sql = "DELETE FROM " TABLE_NAME " WHERE name = 'Bob';";
    rc = sqlite3_exec(db, sql, callback, "Delete data", &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot delete data: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return 1;
    }

    // Close the database
    sqlite3_close(db);

    return 0;
}