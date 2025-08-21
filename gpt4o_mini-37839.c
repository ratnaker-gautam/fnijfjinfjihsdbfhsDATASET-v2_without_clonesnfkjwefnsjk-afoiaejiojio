//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

#define DB_NAME "fantasy_world.db"

// Function to create a table in the database
void create_table(sqlite3 *db) {
    char *err_msg = 0;
    const char *sql = "CREATE TABLE IF NOT EXISTS Creatures("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "NAME TEXT NOT NULL,"
                      "TYPE TEXT NOT NULL,"
                      "POWER INTEGER NOT NULL);";

    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

// Function to add a creature to the database
void add_creature(sqlite3 *db, const char *name, const char *type, int power) {
    char *err_msg = 0;
    char sql[256];
    snprintf(sql, sizeof(sql), "INSERT INTO Creatures (NAME, TYPE, POWER) VALUES ('%s', '%s', %d);", name, type, power);

    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Creature '%s' added successfully!\n", name);
    }
}

// Function to query the creatures
void query_creatures(sqlite3 *db) {
    const char *sql = "SELECT * FROM Creatures;";
    sqlite3_stmt *stmt;

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to fetch data: %s\n", sqlite3_errmsg(db));
        return;
    }

    printf("\n--- List of Creatures ---\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *name = sqlite3_column_text(stmt, 1);
        const unsigned char *type = sqlite3_column_text(stmt, 2);
        int power = sqlite3_column_int(stmt, 3);
        printf("ID: %d, Name: %s, Type: %s, Power: %d\n", id, name, type, power);
    }
    sqlite3_finalize(stmt);
}

// Function to search for a creature by name
void search_creature(sqlite3 *db, const char *name) {
    sqlite3_stmt *stmt;
    char sql[256];
    snprintf(sql, sizeof(sql), "SELECT * FROM Creatures WHERE NAME = '%s';", name);

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to fetch data: %s\n", sqlite3_errmsg(db));
        return;
    }

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *type = sqlite3_column_text(stmt, 2);
        int power = sqlite3_column_int(stmt, 3);
        printf("Found! ID: %d, Name: %s, Type: %s, Power: %d\n", id, name, type, power);
    } else {
        printf("Creature '%s' not found!\n", name);
    }
    sqlite3_finalize(stmt);
}

// Function to delete a creature by name
void delete_creature(sqlite3 *db, const char *name) {
    char *err_msg = 0;
    char sql[256];
    snprintf(sql, sizeof(sql), "DELETE FROM Creatures WHERE NAME = '%s';", name);

    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Creature '%s' deleted successfully!\n", name);
    }
}

// Main function
int main(void) {
    sqlite3 *db;
    int rc = sqlite3_open(DB_NAME, &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    create_table(db);
    add_creature(db, "Dragon", "Fire", 100);
    add_creature(db, "Unicorn", "Magic", 75);
    add_creature(db, "Centaur", "Beast", 50);
    
    query_creatures(db);
    
    printf("\nSearching for Unicorn...\n");
    search_creature(db, "Unicorn");
    
    printf("\nDeleting Dragon...\n");
    delete_creature(db, "Dragon");
    
    query_creatures(db);

    sqlite3_close(db);
    return 0;
}