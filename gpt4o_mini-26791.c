//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// A mythical query of the Grand Database of the Kingdom

// This function will be called to execute our SQL quest 
int execute_query(sqlite3 *db, const char *sql) {
    char *err_msg = 0;
    
    // Handling the execution of the SQL command
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    
    if (rc != SQLITE_OK ) {
        fprintf(stderr, "Cannot execute query: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
    return rc;
}

void view_all_knights(sqlite3 *db) {
    const char *sql = "SELECT * FROM Knights ORDER BY honor DESC;";
    sqlite3_stmt *stmt;

    // Prepare statement for querying the Knights
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK) {
        printf("Behold the Knights of the Realm!\n");
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char *name = (const char *)sqlite3_column_text(stmt, 1);
            const char *title = (const char *)sqlite3_column_text(stmt, 2);
            int honor = sqlite3_column_int(stmt, 3);
            printf("Knight: %s, Title: %s, Honor: %d\n", name, title, honor);
        }
    } else {
        printf("Could not prepare the statement: %s\n", sqlite3_errmsg(db));
    }
    
    sqlite3_finalize(stmt);
}

void add_knight(sqlite3 *db, const char *name, const char *title, int honor) {
    char sql[256];
    snprintf(sql, sizeof(sql), "INSERT INTO Knights (name, title, honor) VALUES ('%s', '%s', %d);", name, title, honor);
    execute_query(db, sql);
    printf("A new knight has been added: %s the %s with honor %d.\n", name, title, honor);
}

void find_knight(sqlite3 *db, const char *name) {
    char sql[256];
    sqlite3_stmt *stmt;

    snprintf(sql, sizeof(sql), "SELECT * FROM Knights WHERE name='%s';", name);

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            const char *knight_name = (const char *)sqlite3_column_text(stmt, 1);
            const char *title = (const char *)sqlite3_column_text(stmt, 2);
            int honor = sqlite3_column_int(stmt, 3);
            printf("Found Knight: %s, Title: %s, Honor: %d\n", knight_name, title, honor);
        } else {
            printf("No knight named %s was found in the archives.\n", name);
        }
    } else {
        printf("Could not prepare the search statement: %s\n", sqlite3_errmsg(db));
    }
    
    sqlite3_finalize(stmt);
}

int main(void) {
    sqlite3 *db;
    int rc = sqlite3_open("medieval_kingdom.db", &db); // The sacred database of the kingdom

    if (rc) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        return rc;
    }
    
    // Create a table for knights if it does not exist
    const char *sql_create_table = 
        "CREATE TABLE IF NOT EXISTS Knights ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT NOT NULL,"
        "title TEXT NOT NULL,"
        "honor INTEGER NOT NULL);";

    execute_query(db, sql_create_table);

    // Add knights to our database 
    add_knight(db, "Lancelot", "Brave", 95);
    add_knight(db, "Galahad", "Pure", 100);
    add_knight(db, "Tristan", "Noble", 88);

    // View all knights in the kingdom
    view_all_knights(db);

    // Search for a specific knight
    find_knight(db, "Lancelot");

    // Closing the sacred database of the kingdom
    sqlite3_close(db);
    return 0;
}