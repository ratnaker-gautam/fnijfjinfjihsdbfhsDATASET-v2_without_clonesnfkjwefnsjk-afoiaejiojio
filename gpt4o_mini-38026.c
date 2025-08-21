//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_NAME "mind_bend.db"

// Function to create a table if it doesn't exist
void createTable(sqlite3 *db) {
    char *errMsg = 0;
    const char *sql = "CREATE TABLE IF NOT EXISTS Dreams("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "Description TEXT NOT NULL);";

    if (sqlite3_exec(db, sql, NULL, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "Can't create table: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Table created successfully or already exists!\n");
    }
}

// Function to insert a dream into the database
void insertDream(sqlite3 *db, const char *description) {
    char *errMsg = 0;
    char sql[256];

    snprintf(sql, sizeof(sql), "INSERT INTO Dreams (Description) VALUES ('%s');", description);

    if (sqlite3_exec(db, sql, NULL, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "Can't insert data: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Dream inserted: %s\n", description);
    }
}

// Function to display all dreams from the database
void displayDreams(sqlite3 *db) {
    const char *sql = "SELECT * FROM Dreams;";
    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to fetch data: %s\n", sqlite3_errmsg(db));
        return;
    }

    printf("Dreams you've shared:\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char *description = (const char *)sqlite3_column_text(stmt, 1);
        printf("ID: %d, Description: %s\n", id, description);
    }

    sqlite3_finalize(stmt);
}

// The magical main function where dreams come true
int main(int argc, char *argv[]) {
    sqlite3 *db;
    char *errMsg = 0;

    // Open the database (create it if it doesn't exist)
    int rc = sqlite3_open(DB_NAME, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    } else {
        printf("Opened database successfully!\n");
    }

    // Create the Dreams table
    createTable(db);

    // Insert some sample dreams with a twist of imagination
    char *dreams[] = {
        "Flying like a bird over infinite seas",
        "Finding a door to another dimension",
        "Dancing with my future self under moonlight",
        "Talking to trees that tell ancient secrets"
    };

    for (int i = 0; i < sizeof(dreams) / sizeof(dreams[0]); i++) {
        insertDream(db, dreams[i]);
    }

    // Display the dreams to the user
    displayDreams(db);

    // Close the database
    sqlite3_close(db);
    printf("Closed the database with a flourish!\n");

    return EXIT_SUCCESS;
}