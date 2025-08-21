//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

#define DB_NAME "example.db"

void create_table(sqlite3 *db) {
    char *err_msg = 0;
    const char *sql = "CREATE TABLE IF NOT EXISTS Friends(Id INTEGER PRIMARY KEY, Name TEXT, Age INTEGER);";
    
    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "Failed to create table: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

void insert_friend(sqlite3 *db, const char *name, int age) {
    char *err_msg = 0;
    char sql[200];
    snprintf(sql, sizeof(sql), "INSERT INTO Friends(Name, Age) VALUES('%s', %d);", name, age);
    
    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "Failed to insert data: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

void select_friends(sqlite3 *db) {
    const char *sql = "SELECT * FROM Friends;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to fetch data: %s\n", sqlite3_errmsg(db));
        return;
    }
    
    printf("\nFriends List:\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        printf("ID: %d, Name: %s, Age: %d\n", id, name, age);
    }
    
    sqlite3_finalize(stmt);
}

void update_friend(sqlite3 *db, int id, const char *name, int age) {
    char *err_msg = 0;
    char sql[200];
    snprintf(sql, sizeof(sql), "UPDATE Friends SET Name = '%s', Age = %d WHERE Id = %d;", name, age, id);
    
    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "Failed to update data: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

void delete_friend(sqlite3 *db, int id) {
    char *err_msg = 0;
    char sql[100];
    snprintf(sql, sizeof(sql), "DELETE FROM Friends WHERE Id = %d;", id);
    
    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "Failed to delete data: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

int main() {
    sqlite3 *db;
    int exit = sqlite3_open(DB_NAME, &db);
    
    if (exit) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        return -1;
    }

    create_table(db);
    
    insert_friend(db, "Alice", 30);
    insert_friend(db, "Bob", 25);
    insert_friend(db, "Charlie", 28);
    
    select_friends(db);

    update_friend(db, 1, "Alice Smith", 31);
    
    printf("\nUpdated Friends List:\n");
    select_friends(db);
    
    delete_friend(db, 2);
    
    printf("\nFriends List After Deletion:\n");
    select_friends(db);

    sqlite3_close(db);
    return 0;
}