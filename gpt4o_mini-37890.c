//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

void journalistBanter() {
    printf("Watson, step closer, the shadows grow long and the mystery thickens!\n");
    printf("We've gathered a few clues; let us parse through them with scrutiny.\n");
}

void executeQuery(sqlite3 *db, const char *sql) {
    char *errMsg = 0;
    int rc;

    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

int callback(void *data, int argc, char **argv, char **azColName) {
    printf("%s: ", (const char *)data);
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

void queryClues(sqlite3 *db) {
    const char *data = "Callback function called";
    const char *sql = "SELECT * FROM Clues;";

    printf("Querying the clues...\n");
    executeQuery(db, sql);

    sqlite3_exec(db, sql, callback, (void *)data, NULL);
}

void createTables(sqlite3 *db) {
    const char *sqlClues = "CREATE TABLE IF NOT EXISTS Clues(" \
                            "Id INTEGER PRIMARY KEY AUTOINCREMENT, " \
                            "Description TEXT NOT NULL);";

    const char *sqlSuspects = "CREATE TABLE IF NOT EXISTS Suspects(" \
                               "Id INTEGER PRIMARY KEY AUTOINCREMENT, " \
                               "Name TEXT NOT NULL, " \
                               "Alibi TEXT NOT NULL);";

    executeQuery(db, sqlClues);
    executeQuery(db, sqlSuspects);
}

void insertClue(sqlite3 *db, const char *description) {
    char sql[256];
    sprintf(sql, "INSERT INTO Clues (Description) VALUES ('%s');", description);
    executeQuery(db, sql);
}

void insertSuspect(sqlite3 *db, const char *name, const char *alibi) {
    char sql[256];
    sprintf(sql, "INSERT INTO Suspects (Name, Alibi) VALUES ('%s', '%s');", name, alibi);
    executeQuery(db, sql);
}

void solveMystery(sqlite3 *db) {
    printf("Gathering clues to solve the mystery!\n");

    // Querying the clues
    queryClues(db);

    // Let's execute a fictitious logic to determine the culprit
    printf("Analyzing the suspects...\n");
    const char *sql = "SELECT * FROM Suspects WHERE Alibi NOT LIKE '%Home%';";

    const char *data = "Suspect(s) found:";
    printf("\nInvestigating Suspects:\n");
    sqlite3_exec(db, sql, callback, (void *)data, NULL);
}

int main() {
    sqlite3 *db;

    journalistBanter();
  
    int exit = sqlite3_open("sherlock_mystery.db", &db);
    if (exit) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        return 1;
    } else {
        fprintf(stderr, "Opened database successfully\n");
    }

    createTables(db);

    // Insert fictional clues and suspects
    insertClue(db, "A blood-stained handkerchief found near the crime scene.");
    insertClue(db, "Footprints leading to Baker Street.");
    insertClue(db, "A revolver with missing bullets behind the curtain.");
    
    insertSuspect(db, "John Doe", "Was Home.");
    insertSuspect(db, "Mary Jane", "Saw a Movie.");
    insertSuspect(db, "Arthur Conan", "Was writing all night.");

    // Solve the mystery
    solveMystery(db);
    
    sqlite3_close(db);
    return 0;
}