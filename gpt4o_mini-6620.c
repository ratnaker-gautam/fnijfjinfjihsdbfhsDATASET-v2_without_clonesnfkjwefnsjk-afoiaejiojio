//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

// Function to create a database and a table
void create_db(sqlite3 *db) {
    const char *sql_create_table = "CREATE TABLE IF NOT EXISTS Users ("
                                    "Id INTEGER PRIMARY KEY AUTOINCREMENT, "
                                    "Name TEXT NOT NULL, "
                                    "Age INTEGER NOT NULL);";
    char *err_msg = 0;

    if (sqlite3_exec(db, sql_create_table, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "Failed to create table: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

// Function to insert a user into the database
void insert_user(sqlite3 *db, const char *name, int age) {
    char *err_msg = 0;
    char sql_insert[256];

    snprintf(sql_insert, sizeof(sql_insert), "INSERT INTO Users (Name, Age) VALUES ('%s', %d);", name, age);

    if (sqlite3_exec(db, sql_insert, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "Failed to insert user: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("User %s added successfully!\n", name);
    }
}

// Function to fetch and display all users from the database
void fetch_users(sqlite3 *db) {
    const char *sql_select = "SELECT * FROM Users;";
    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql_select, -1, &stmt, 0) == SQLITE_OK) {
        printf("Fetching Users:\n");
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            const unsigned char *name = sqlite3_column_text(stmt, 1);
            int age = sqlite3_column_int(stmt, 2);
            printf("Id: %d, Name: %s, Age: %d\n", id, name, age);
        }
        sqlite3_finalize(stmt);
    } else {
        fprintf(stderr, "Failed to fetch users: %s\n", sqlite3_errmsg(db));
    }
}

// Function to introspect the age distribution of users
void introspect_age_distribution(sqlite3 *db) {
    const char *sql_avg_age = "SELECT AVG(Age) FROM Users;";
    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql_avg_age, -1, &stmt, 0) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            double avg_age = sqlite3_column_double(stmt, 0);
            printf("Average Age of Users: %.2f\n", avg_age);
        }
        sqlite3_finalize(stmt);
    } else {
        fprintf(stderr, "Failed to fetch average age: %s\n", sqlite3_errmsg(db));
    }
}

int main() {
    sqlite3 *db;
    
    // Open the database
    if (sqlite3_open("users.db", &db) != SQLITE_OK) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create table
    create_db(db);

    // Insert some users
    insert_user(db, "Alice", 30);
    insert_user(db, "Bob", 25);
    insert_user(db, "Charlie", 35);
    
    // Fetch and display users
    fetch_users(db);
    
    // Introspect age distribution
    introspect_age_distribution(db);

    // Close the database
    sqlite3_close(db);
    return 0;
}