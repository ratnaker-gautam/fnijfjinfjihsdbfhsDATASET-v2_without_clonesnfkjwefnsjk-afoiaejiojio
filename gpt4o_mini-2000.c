//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Function to create a new database and table
int create_database(const char *db_name) {
    sqlite3 *db;
    int exit = sqlite3_open(db_name, &db);
    
    if (exit != SQLITE_OK) {
        fprintf(stderr, "Error opening SQLite database: %s\n", sqlite3_errmsg(db));
        return exit;
    } 

    const char *create_table_sql = 
        "CREATE TABLE IF NOT EXISTS Users ("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
        "Name TEXT NOT NULL, "
        "Age INTEGER NOT NULL);";

    char *error_message;
    exit = sqlite3_exec(db, create_table_sql, 0, 0, &error_message);

    if (exit != SQLITE_OK) {
        fprintf(stderr, "Error creating table: %s\n", error_message);
        sqlite3_free(error_message);
    } else {
        printf("Table created successfully!\n");
    }

    sqlite3_close(db);
    return exit;
}

// Function to insert a user into the database
int insert_user(const char *db_name, const char *name, int age) {
    sqlite3 *db;
    char *error_message;

    int exit = sqlite3_open(db_name, &db);

    if (exit != SQLITE_OK) {
        fprintf(stderr, "Error opening SQLite database: %s\n", sqlite3_errmsg(db));
        return exit;
    }

    char sql[200];
    snprintf(sql, sizeof(sql), "INSERT INTO Users (Name, Age) VALUES ('%s', %d);", name, age);

    exit = sqlite3_exec(db, sql, 0, 0, &error_message);
    if (exit != SQLITE_OK) {
        fprintf(stderr, "Error inserting user: %s\n", error_message);
        sqlite3_free(error_message);
    } else {
        printf("User inserted successfully: %s, %d\n", name, age);
    }

    sqlite3_close(db);
    return exit;
}

// Callback function to display the results of the SELECT query
int display_users(void *NotUsed, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s: %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to query and display all users from the database
int query_users(const char *db_name) {
    sqlite3 *db;
    char *error_message;

    int exit = sqlite3_open(db_name, &db);
    
    if (exit != SQLITE_OK) {
        fprintf(stderr, "Error opening SQLite database: %s\n", sqlite3_errmsg(db));
        return exit;
    }

    const char *select_sql = "SELECT * FROM Users;";
    exit = sqlite3_exec(db, select_sql, display_users, 0, &error_message);

    if (exit != SQLITE_OK) {
        fprintf(stderr, "Error querying users: %s\n", error_message);
        sqlite3_free(error_message);
    }
    
    sqlite3_close(db);
    return exit;
}

// Main function to demonstrate database operations
int main() {
    const char *db_name = "users.db";

    // Create database and users table
    create_database(db_name);

    // Insert some users into the database
    insert_user(db_name, "Alice", 30);
    insert_user(db_name, "Bob", 25);
    insert_user(db_name, "Charlie", 35);

    // Query and display all users from the database
    printf("Listing all users:\n");
    query_users(db_name);

    return 0;
}