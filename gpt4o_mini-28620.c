//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function to handle SQLite errors
void handle_sqlite_error(int rc, sqlite3 *db) {
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQLite error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }
}

// Function to create a sample table
void create_table(sqlite3 *db) {
    const char *create_table_sql = "CREATE TABLE IF NOT EXISTS Users ("
                                    "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                                    "Name TEXT NOT NULL, "
                                    "Age INTEGER NOT NULL);";

    char *err_msg = 0;
    int rc = sqlite3_exec(db, create_table_sql, 0, 0, &err_msg);
    
    handle_sqlite_error(rc, db);
}

// Function to insert a user record into the database
void insert_user(sqlite3 *db, const char *name, int age) {
    const char *insert_sql = "INSERT INTO Users (Name, Age) VALUES (?, ?);";
    sqlite3_stmt *stmt;

    int rc = sqlite3_prepare_v2(db, insert_sql, -1, &stmt, 0);
    
    handle_sqlite_error(rc, db);
    
    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, age);

    rc = sqlite3_step(stmt);
    handle_sqlite_error(rc, db);

    sqlite3_finalize(stmt);
    printf("User %s inserted successfully.\n", name);
}

// Function to query and display all users
void query_users(sqlite3 *db) {
    const char *query_sql = "SELECT ID, Name, Age FROM Users;";
    sqlite3_stmt *stmt;

    int rc = sqlite3_prepare_v2(db, query_sql, -1, &stmt, 0);
    
    handle_sqlite_error(rc, db);
    
    printf("User List:\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        printf("ID: %d, Name: %s, Age: %d\n", id, name, age);
    }

    sqlite3_finalize(stmt);
}

// Function to delete a user
void delete_user(sqlite3 *db, int id) {
    const char *delete_sql = "DELETE FROM Users WHERE ID = ?;";
    sqlite3_stmt *stmt;

    int rc = sqlite3_prepare_v2(db, delete_sql, -1, &stmt, 0);
    handle_sqlite_error(rc, db);

    sqlite3_bind_int(stmt, 1, id);

    rc = sqlite3_step(stmt);
    handle_sqlite_error(rc, db);

    sqlite3_finalize(stmt);
    printf("User with ID %d deleted successfully.\n", id);
}

// Main function
int main() {
    sqlite3 *db;
    int rc = sqlite3_open("users.db", &db);
    handle_sqlite_error(rc, db);

    create_table(db);

    // Insert sample users
    insert_user(db, "Alice", 30);
    insert_user(db, "Bob", 25);
    insert_user(db, "Chris", 35);

    // Query users
    query_users(db);

    // Delete a user with ID 1
    delete_user(db, 1);

    // Query users again after deletion
    query_users(db);

    sqlite3_close(db);
    return 0;
}