//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Callback function to display results
static int callback(void *data, int argc, char **argv, char **azColName) {
    // Print each row of the result
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

int main(int argc, char *argv[]) {
    sqlite3 *db;
    char *err_msg = 0;
    int rc;

    // Open a new database (or connect to an existing one)
    rc = sqlite3_open("example.db", &db);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create a table
    const char *sql_create_table = 
        "CREATE TABLE IF NOT EXISTS Students ("
        "Id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "Name TEXT NOT NULL, "
        "Age INTEGER NOT NULL, "
        "Major TEXT NOT NULL);";

    // Execute create table SQL
    rc = sqlite3_exec(db, sql_create_table, 0, 0, &err_msg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        return 1;
    }

    // Insert records into the Students table
    const char *sql_insert = 
        "INSERT INTO Students (Name, Age, Major) VALUES "
        "('Alice', 20, 'Computer Science'), "
        "('Bob', 22, 'Mathematics'), "
        "('Charlie', 21, 'Physics');";
    
    rc = sqlite3_exec(db, sql_insert, 0, 0, &err_msg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        return 1;
    }

    // Query the Students table
    const char *sql_select = "SELECT * FROM Students;";
    
    rc = sqlite3_exec(db, sql_select, callback, 0, &err_msg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        return 1;
    }

    // Update a record
    const char *sql_update = 
        "UPDATE Students SET Age = 23 WHERE Name = 'Bob';";
    
    rc = sqlite3_exec(db, sql_update, 0, 0, &err_msg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        return 1;
    }

    // Delete a record
    const char *sql_delete = 
        "DELETE FROM Students WHERE Name = 'Alice';";
    
    rc = sqlite3_exec(db, sql_delete, 0, 0, &err_msg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        return 1;
    }

    // Query the Students table again to see changes
    rc = sqlite3_exec(db, sql_select, callback, 0, &err_msg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        return 1;
    }

    // Close the database connection
    sqlite3_close(db);
    return 0;
}