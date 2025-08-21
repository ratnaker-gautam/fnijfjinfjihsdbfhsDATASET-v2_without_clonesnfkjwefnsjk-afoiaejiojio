//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

#define DATABASE_NAME "example.db"

// Function to create a table
void create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS Users ("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                      "Name TEXT NOT NULL, "
                      "Email TEXT NOT NULL UNIQUE);";
    char *errMsg;
    if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Table created successfully.\n");
    }
}

// Function to insert user data
void insert_user(sqlite3 *db, const char *name, const char *email) {
    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO Users (Name, Email) VALUES (?, ?);";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 2, email, -1, SQLITE_STATIC);

        if (sqlite3_step(stmt) != SQLITE_DONE) {
            fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        } else {
            printf("User added: %s, %s\n", name, email);
        }
    } else {
        fprintf(stderr, "Preparation failed: %s\n", sqlite3_errmsg(db));
    }
    sqlite3_finalize(stmt);
}

// Function to query users
void query_users(sqlite3 *db) {
    const char *sql = "SELECT * FROM Users;";
    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK) {
        printf("ID\tName\t\tEmail\n");
        printf("------------------------------------\n");
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            const char *name = (const char *)sqlite3_column_text(stmt, 1);
            const char *email = (const char *)sqlite3_column_text(stmt, 2);
            printf("%d\t%s\t%s\n", id, name, email);
        }
    } else {
        fprintf(stderr, "Preparation failed: %s\n", sqlite3_errmsg(db));
    }
    sqlite3_finalize(stmt);
}

// Function to close the database
void close_database(sqlite3 *db) {
    sqlite3_close(db);
    printf("Database closed successfully.\n");
}

int main() {
    sqlite3 *db;
    int rc;

    rc = sqlite3_open(DATABASE_NAME, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return rc;
    }
    printf("Opened database successfully.\n");

    create_table(db);

    // Sample insertion of users
    insert_user(db, "Alice Smith", "alice@example.com");
    insert_user(db, "Bob Johnson", "bob@example.com");

    // Query the users
    query_users(db);

    // Close database
    close_database(db);
    return 0;
}