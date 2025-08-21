//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Structure for holding the details of a game
typedef struct {
    int id;
    char name[50];
    char genre[30];
    int release_year;
} Game;

// Callback function for SQLite query
int callback(void *data, int argc, char **argv, char **azColName) {
    Game *game = (Game *)data;
    game->id = atoi(argv[0]);
    strncpy(game->name, argv[1], 49);
    strncpy(game->genre, argv[2], 29);
    game->release_year = atoi(argv[3]);
    return 0; 
}

// Function to query for a specific game by name
void query_game(sqlite3 *db, const char *game_name) {
    char *err_msg = 0;
    char sql[256];
    Game game;

    snprintf(sql, sizeof(sql), "SELECT * FROM Games WHERE name='%s';", game_name);
    
    if (sqlite3_exec(db, sql, callback, &game, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Retrieved Game: ID=%d, Name=%s, Genre=%s, Year=%d\n", 
            game.id, game.name, game.genre, game.release_year);
    }
}

// Function to list all games in the database
void list_games(sqlite3 *db) {
    char *err_msg = 0;
    const char *sql = "SELECT * FROM Games;";
    Game game;

    if (sqlite3_exec(db, sql, callback, &game, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

// Main function to demonstrate database querying
int main(int argc, char **argv) {
    sqlite3 *db;
    int rc;

    // Open the database
    rc = sqlite3_open("games.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create table if it does not exist
    char *err_msg = 0;
    const char *create_sql = 
        "CREATE TABLE IF NOT EXISTS Games ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT NOT NULL,"
        "genre TEXT NOT NULL,"
        "release_year INTEGER NOT NULL);";

    rc = sqlite3_exec(db, create_sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }

    // Example of inserting data
    const char *insert_sql = 
        "INSERT INTO Games (name, genre, release_year) VALUES "
        "('The Legend of Zelda', 'Adventure', 1986), "
        "('Super Mario Bros.', 'Platform', 1985), "
        "('Final Fantasy VII', 'RPG', 1997);";

    rc = sqlite3_exec(db, insert_sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }

    // Query for a specific game
    printf("Querying for a game...\n");
    query_game(db, "Final Fantasy VII");

    // List all games
    printf("Listing all games...\n");
    list_games(db);

    // Close the database
    sqlite3_close(db);
    return 0;
}