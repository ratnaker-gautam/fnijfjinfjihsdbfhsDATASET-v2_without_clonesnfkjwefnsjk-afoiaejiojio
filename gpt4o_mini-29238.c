//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define DB_NAME "my_friends.db"

// Function to create a table to store friends information
int create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS friends ("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                      "name TEXT NOT NULL, "
                      "age INTEGER NOT NULL);";
    char *err_msg = NULL;
    
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        return rc;
    }
    printf("Table created successfully!\n");
    return SQLITE_OK;
}

// Function to insert a friend into the database
int insert_friend(sqlite3 *db, const char *name, int age) {
    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO friends (name, age) VALUES (?, ?);";
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return rc;
    }
    
    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, age);
    
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(db));
    } else {
        printf("Friend %s added!\n", name);
    }
    
    sqlite3_finalize(stmt);
    return rc;
}

// Function for retrieving all friends from the database
void retrieve_friends(sqlite3 *db) {
    sqlite3_stmt *stmt;
    const char *sql = "SELECT * FROM friends;";
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return;
    }
    
    printf("Friends List:\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        printf("ID: %d, Name: %s, Age: %d\n", id, name, age);
    }
    
    sqlite3_finalize(stmt);
}

// Main function to bring it all together
int main() {
    sqlite3 *db;
    int rc = sqlite3_open(DB_NAME, &db);
    
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return rc;
    }
    printf("Opened database successfully\n");

    // Create the friends table
    if (create_table(db) != SQLITE_OK) {
        sqlite3_close(db);
        return 1;
    }

    // Insert some friends
    insert_friend(db, "Alice", 30);
    insert_friend(db, "Bob", 25);
    insert_friend(db, "Charlie", 35);
    
    // Retrieve and display all friends
    retrieve_friends(db);

    // Final cleanup
    sqlite3_close(db);
    printf("Database connection closed. Bye!\n");
    return 0;
}