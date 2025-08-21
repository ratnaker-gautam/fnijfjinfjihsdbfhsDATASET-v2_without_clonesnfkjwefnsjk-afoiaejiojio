//LLAMA2-13B DATASET v1.0 Category: Database querying ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_NAME "kingdom_database.db"

// Structure to hold the data
typedef struct {
    int id;
    char name[50];
    char kingdom[50];
} knight_t;

// Function to create the database
void create_database() {
    sqlite3 *db;
    char *err_msg;

    // Open the database
    db = sqlite3_open(DB_NAME, &err_msg);
    if (db == NULL) {
        fprintf(stderr, "Error opening database: %s\n", err_msg);
        exit(1);
    }

    // Create the tables
    sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS knights (id INTEGER PRIMARY KEY, name TEXT NOT NULL, kingdom TEXT NOT NULL)", NULL, NULL, NULL);

    // Close the database
    sqlite3_close(db);
}

// Function to insert data into the database
void insert_data() {
    sqlite3 *db;
    char *err_msg;

    // Open the database
    db = sqlite3_open(DB_NAME, &err_msg);
    if (db == NULL) {
        fprintf(stderr, "Error opening database: %s\n", err_msg);
        exit(1);
    }

    // Insert data
    sqlite3_exec(db, "INSERT INTO knights (name, kingdom) VALUES ('Sir Lancelot', 'Camelot')", NULL, NULL, NULL);
    sqlite3_exec(db, "INSERT INTO knights (name, kingdom) VALUES ('Sir Gawain', 'Camelot')", NULL, NULL, NULL);
    sqlite3_exec(db, "INSERT INTO knights (name, kingdom) VALUES ('Sir Percival', 'Camelot')", NULL, NULL, NULL);

    // Close the database
    sqlite3_close(db);
}

// Function to query the database
void query_data() {
    sqlite3 *db;
    char *err_msg;

    // Open the database
    db = sqlite3_open(DB_NAME, &err_msg);
    if (db == NULL) {
        fprintf(stderr, "Error opening database: %s\n", err_msg);
        exit(1);
    }

    // Query the data
    sqlite3_stmt *stmt;
    sqlite3_prepare(db, "SELECT * FROM knights", -1, &stmt, NULL);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        char *name = (char *)sqlite3_column_text(stmt, 1);
        char *kingdom = (char *)sqlite3_column_text(stmt, 2);
        printf("Knight %d: %s (%s)\n", id, name, kingdom);
    }

    // Close the database
    sqlite3_close(db);
}

int main() {
    // Create the database
    create_database();

    // Insert data
    insert_data();

    // Query the data
    query_data();

    return 0;
}