//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// A database of love letters
static char *love_letters[] = {
    "My dearest, your eyes are like stars, twinkling with mischief and desire.",
    "My heart beats like a drum, a rhythmic symphony of love for you.",
    "Your smile is the sunbeam that brightens my darkest days.",
    "Your laughter is a melody that fills my soul with joy.",
    "Your touch is a spark that ignites a fire within me.",
    "I am lost in your embrace, a willing captive of your love.",
    "My love for you is a boundless ocean, forever ebbing and flowing with passion.",
    "You are the soulmate I've been searching for, the missing piece of my heart.",
    "Our love is a tapestry woven with threads of passion, devotion, and eternal bliss.",
    "In your arms, I find solace, a sanctuary where love blooms eternally.",
    "Your love is a beacon, guiding me through the storms of life.",
    "With you by my side, I am invincible, a warrior of love."
};

// A function to get a random love letter
char *get_random_love_letter() {
    return love_letters[rand() % (sizeof(love_letters) / sizeof(char *))];
}

// A function to query the database of love letters
void query_love_letters(sqlite3 *db) {
    // Prepare the statement
    sqlite3_stmt *stmt;
    const char *sql = "SELECT * FROM love_letters WHERE category = ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Error: Could not prepare statement: %s\n", sqlite3_errmsg(db));
        return;
    }

    // Bind the category parameter
    const char *category = "Romantic";
    if (sqlite3_bind_text(stmt, 1, category, -1, SQLITE_STATIC) != SQLITE_OK) {
        fprintf(stderr, "Error: Could not bind category parameter: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return;
    }

    // Execute the statement
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        // Get the love letter
        const char *love_letter = (const char *)sqlite3_column_text(stmt, 0);

        // Print the love letter
        printf("%s\n\n", love_letter);
    }

    // Finalize the statement
    sqlite3_finalize(stmt);
}

int main() {
    // Open the database
    sqlite3 *db;
    if (sqlite3_open("love_letters.db", &db) != SQLITE_OK) {
        fprintf(stderr, "Error: Could not open database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Seed the database with love letters
    for (int i = 0; i < sizeof(love_letters) / sizeof(char *); i++) {
        char *sql = "INSERT INTO love_letters (category, letter) VALUES (?, ?);";
        sqlite3_stmt *stmt;
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
            fprintf(stderr, "Error: Could not prepare statement: %s\n", sqlite3_errmsg(db));
            sqlite3_close(db);
            return EXIT_FAILURE;
        }

        if (sqlite3_bind_text(stmt, 1, "Romantic", -1, SQLITE_STATIC) != SQLITE_OK) {
            fprintf(stderr, "Error: Could not bind category parameter: %s\n", sqlite3_errmsg(db));
            sqlite3_finalize(stmt);
            sqlite3_close(db);
            return EXIT_FAILURE;
        }

        if (sqlite3_bind_text(stmt, 2, love_letters[i], -1, SQLITE_STATIC) != SQLITE_OK) {
            fprintf(stderr, "Error: Could not bind letter parameter: %s\n", sqlite3_errmsg(db));
            sqlite3_finalize(stmt);
            sqlite3_close(db);
            return EXIT_FAILURE;
        }

        if (sqlite3_step(stmt) != SQLITE_DONE) {
            fprintf(stderr, "Error: Could not insert love letter: %s\n", sqlite3_errmsg(db));
            sqlite3_finalize(stmt);
            sqlite3_close(db);
            return EXIT_FAILURE;
        }

        sqlite3_finalize(stmt);
    }

    // Query the database for romantic love letters
    query_love_letters(db);

    // Close the database
    sqlite3_close(db);

    return EXIT_SUCCESS;
}