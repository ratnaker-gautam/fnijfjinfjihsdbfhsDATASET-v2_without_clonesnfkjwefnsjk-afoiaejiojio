//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define DB_NAME "mythical_creatures.db"

void check_sql_error(int rc) {
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQLite error: %s\n", sqlite3_errmsg(NULL));
        sqlite3_close(NULL);
        exit(1);
    }
}

void create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS Creatures ("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                      "Name TEXT NOT NULL, "
                      "Habitat TEXT NOT NULL, "
                      "Power TEXT NOT NULL);";
    char *errMsg = 0;

    check_sql_error(sqlite3_exec(db, sql, 0, 0, &errMsg));
}

void insert_creature(sqlite3 *db, const char *name, const char *habitat, const char *power) {
    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO Creatures (Name, Habitat, Power) VALUES (?, ?, ?);";
    
    check_sql_error(sqlite3_prepare_v2(db, sql, -1, &stmt, 0));
    
    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, habitat, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, power, -1, SQLITE_STATIC);

    check_sql_error(sqlite3_step(stmt));
    sqlite3_finalize(stmt);
}

void query_creatures(sqlite3 *db) {
    const char *sql = "SELECT * FROM Creatures;";
    sqlite3_stmt *stmt;

    check_sql_error(sqlite3_prepare_v2(db, sql, -1, &stmt, 0));

    printf("ID | Name              | Habitat       | Power         \n");
    printf("---|-------------------|---------------|---------------\n");

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char *name = (const char*)sqlite3_column_text(stmt, 1);
        const char *habitat = (const char*)sqlite3_column_text(stmt, 2);
        const char *power = (const char*)sqlite3_column_text(stmt, 3);
        printf("%2d | %-17s | %-13s | %-13s \n", id, name, habitat, power);
    }
    sqlite3_finalize(stmt);
}

int main() {
    sqlite3 *db;
    
    // Open the database
    check_sql_error(sqlite3_open(DB_NAME, &db));

    // Create table
    create_table(db);
    
    // Insert some mythical creatures
    insert_creature(db, "Dragon", "Mountains", "Fire Breathing");
    insert_creature(db, "Unicorn", "Forests", "Healing");
    insert_creature(db, "Mermaid", "Oceans", "Underwater Breathing");
    insert_creature(db, "Phoenix", "Deserts", "Rebirth");
    insert_creature(db, "Griffin", "Plains", "Strength and Agility");
    
    // Query and display creatures
    query_creatures(db);
    
    // Close the database
    sqlite3_close(db);
    
    return 0;
}