//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function to execute a SQL query and print the results
int execute_query(sqlite3 *db, const char *sql) {
    char *err_msg = 0;
    int rc;
    
    // Callback function to display results
    int callback(void *data, int argc, char **argv, char **azColName) {
        for (int i = 0; i < argc; i++) {
            printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
        }
        printf("\n");
        return 0;
    }

    // Execute SQL statement
    rc = sqlite3_exec(db, sql, callback, 0, &err_msg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
    return rc;
}

// Function to create a table
void create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS Users("
                      "Id INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "Name TEXT NOT NULL,"
                      "Age INTEGER NOT NULL,"
                      "Email TEXT UNIQUE);";
    
    execute_query(db, sql);
}

// Function to insert data into the table
void insert_data(sqlite3 *db, const char *name, int age, const char *email) {
    char sql[256];
    snprintf(sql, sizeof(sql), "INSERT INTO Users (Name, Age, Email) VALUES ('%s', %d, '%s');", 
             name, age, email);
    
    execute_query(db, sql);
}

// Function to query and display all users
void display_users(sqlite3 *db) {
    const char *sql = "SELECT * FROM Users;";
    execute_query(db, sql);
}

// Function to initialize and open a SQLite database
sqlite3* open_database(const char *filename) {
    sqlite3 *db;
    int rc = sqlite3_open(filename, &db);
    
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return NULL;
    } else {
        printf("Opened database successfully\n");
    }
    return db;
}

// Function to close the database
void close_database(sqlite3 *db) {
    sqlite3_close(db);
}

int main(int argc, char* argv[]) {
    const char *db_name = "test.db";
    sqlite3 *db = open_database(db_name);
    
    if (db == NULL) {
        return EXIT_FAILURE;
    }

    create_table(db);
    
    // Insert sample data
    insert_data(db, "Alice", 30, "alice@example.com");
    insert_data(db, "Bob", 25, "bob@example.com");
    insert_data(db, "Charlie", 28, "charlie@example.com");
    
    printf("Current Users:\n");
    display_users(db);
    
    // Clean up
    printf("Closing database...\n");
    close_database(db);
    
    return EXIT_SUCCESS;
}