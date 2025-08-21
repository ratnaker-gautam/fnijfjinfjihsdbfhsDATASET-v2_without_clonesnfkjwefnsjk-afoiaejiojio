//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define DB_NAME "example.db"

void check(int rc, const char *msg) {
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error %s: %s\n", msg, sqlite3_errmsg(sqlite3_db_handle(msg)));
        exit(EXIT_FAILURE);
    }
}

void create_table(sqlite3 *db) {
    char *err_msg = 0;
    const char *sql = "CREATE TABLE IF NOT EXISTS Friends(Id INTEGER PRIMARY KEY, Name TEXT);";
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    check(rc, err_msg);
    sqlite3_free(err_msg);
}

void insert_friend(sqlite3 *db, const char *name) {
    sqlite3_stmt *stmt;

    char *sql = "INSERT INTO Friends(Name) VALUES (?);";
    check(sqlite3_prepare_v2(db, sql, -1, &stmt, 0), "Preparing statement for insert");

    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);

    check(sqlite3_step(stmt), "Inserting friend into the table");
    
    sqlite3_finalize(stmt);
    printf("Added: %s to the Friends list!\n", name);
}

void query_friends(sqlite3 *db) {
    sqlite3_stmt *stmt;
    
    const char *sql = "SELECT * FROM Friends;";
    check(sqlite3_prepare_v2(db, sql, -1, &stmt, 0), "Preparing statement for query");

    printf("My Friends List:\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char *name = (const char *)sqlite3_column_text(stmt, 1);
        printf("ID: %d, Name: %s\n", id, name);
    }

    sqlite3_finalize(stmt);
}

void delete_friend(sqlite3 *db, int id) {
    sqlite3_stmt *stmt;

    char *sql = "DELETE FROM Friends WHERE Id = ?;";
    check(sqlite3_prepare_v2(db, sql, -1, &stmt, 0), "Preparing statement for delete");

    sqlite3_bind_int(stmt, 1, id);

    check(sqlite3_step(stmt), "Deleting friend from the table");
    
    sqlite3_finalize(stmt);
    printf("Deleted friend with ID: %d from the Friends list!\n", id);
}

void cleanup(sqlite3 *db) {
    sqlite3_close(db);
    printf("Closed the database. See you next time!\n");
}

int main(void) {
    sqlite3 *db;
    int rc = sqlite3_open(DB_NAME, &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    } else {
        printf("Opened database successfully.\n");
    }

    create_table(db);
    
    insert_friend(db, "Alice");
    insert_friend(db, "Bob");
    insert_friend(db, "Charlie");
    
    query_friends(db);

    delete_friend(db, 2); // Assume we delete Bob, who has ID 2
    
    query_friends(db);
    
    cleanup(db);
    
    return 0;
}