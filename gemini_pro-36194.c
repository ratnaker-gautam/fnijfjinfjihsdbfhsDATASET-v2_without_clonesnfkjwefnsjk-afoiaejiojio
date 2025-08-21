//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Our trusty database handle
sqlite3 *db;

// The mystical spell to create our table
const char *create_table = "CREATE TABLE IF NOT EXISTS spells (id INTEGER PRIMARY KEY, name TEXT, incantation TEXT, power INTEGER);";

// The incantation to insert a new spell
const char *insert_spell = "INSERT INTO spells (name, incantation, power) VALUES (?, ?, ?);";

// The ritual to select all spells
const char *select_all_spells = "SELECT * FROM spells;";

int main(void) {
    // Open the mystical tome of spells
    if (sqlite3_open("spells.db", &db) != SQLITE_OK) {
        fprintf(stderr, "Failed to open the database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Cast the incantation to create our table
    if (sqlite3_exec(db, create_table, NULL, NULL, NULL) != SQLITE_OK) {
        fprintf(stderr, "Failed to create the table: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Prepare the incantation to insert a new spell
    sqlite3_stmt *stmt_insert;
    if (sqlite3_prepare_v2(db, insert_spell, -1, &stmt_insert, NULL) != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare the insert statement: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Bind the parameters to the incantation
    sqlite3_bind_text(stmt_insert, 1, "Fireball", -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt_insert, 2, "Ignis, combure!", -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt_insert, 3, 10);

    // Cast the incantation
    if (sqlite3_step(stmt_insert) != SQLITE_DONE) {
        fprintf(stderr, "Failed to insert the spell: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Prepare the ritual to select all spells
    sqlite3_stmt *stmt_select;
    if (sqlite3_prepare_v2(db, select_all_spells, -1, &stmt_select, NULL) != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare the select statement: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Cast the ritual
    while (sqlite3_step(stmt_select) == SQLITE_ROW) {
        // Retrieve the arcane knowledge
        int id = sqlite3_column_int(stmt_select, 0);
        const char *name = sqlite3_column_text(stmt_select, 1);
        const char *incantation = sqlite3_column_text(stmt_select, 2);
        int power = sqlite3_column_int(stmt_select, 3);

        // Decipher the ancient runes
        printf("Spell #%d:\n", id);
        printf("Name: %s\n", name);
        printf("Incantation: %s\n", incantation);
        printf("Power: %d\n\n", power);
    }

    // Clean up the mystical realm
    sqlite3_finalize(stmt_insert);
    sqlite3_finalize(stmt_select);
    sqlite3_close(db);

    return EXIT_SUCCESS;
}