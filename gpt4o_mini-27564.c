//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Let's keep things chill and user-friendly
void display_error(char *message, sqlite3 *db) {
    fprintf(stderr, "Error %s: %s\n", message, sqlite3_errmsg(db));
}

void query_database(sqlite3 *db) {
    const char *sql = "SELECT id, name FROM users;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        display_error("preparing statement", db);
        return;
    }
    
    printf("\n--- Users List ---\n");
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char *name = (const char *)sqlite3_column_text(stmt, 1);
        printf("User ID: %d, Name: %s\n", id, name);
    }

    // Clean up the statement
    sqlite3_finalize(stmt);
}

void create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT NOT NULL);";
    
    char *errMsg = 0;
    if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
        display_error("creating table", db);
        sqlite3_free(errMsg);
    }
}

void insert_user(sqlite3 *db, const char *name) {
    const char *sql = "INSERT INTO users (name) VALUES (?);";
    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        display_error("preparing insert", db);
        return;
    }
    
    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
    
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        display_error("inserting user", db);
    }
    
    // Cleaning up
    sqlite3_finalize(stmt);
}

int main() {
    // Let's open this chill database called "relax.db"
    sqlite3 *db;
    if (sqlite3_open("relax.db", &db)) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }
    
    // Time to create a table if it doesn't exist
    create_table(db);
    
    // Adding some cool users to the party
    insert_user(db, "Alice");
    insert_user(db, "Bob");
    insert_user(db, "Charlie");
    insert_user(db, "David");
    
    // Now let's query and see who's here
    query_database(db);
    
    // Finish our session with a good ol' close
    sqlite3_close(db);
    
    printf("\nThat's all folks! See you next time!\n");
    
    return 0;
}