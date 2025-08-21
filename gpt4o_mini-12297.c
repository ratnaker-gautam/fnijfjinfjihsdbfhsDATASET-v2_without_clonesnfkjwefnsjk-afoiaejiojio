//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

void check_sqlite_error(int rc, sqlite3 *db) {
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQLite error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
}

void create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS Murders ("
                      "ID INTEGER PRIMARY KEY, "
                      "Victim TEXT NOT NULL, "
                      "Suspect TEXT NOT NULL, "
                      "Location TEXT NOT NULL, "
                      "Date TEXT NOT NULL);";
    
    char *err_msg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    check_sqlite_error(rc, db);
}

void insert_data(sqlite3 *db) {
    const char *sql = "INSERT INTO Murders (Victim, Suspect, Location, Date) VALUES "
                      "('John Doe', 'James Moriarty', 'Baker Street', '1895-01-15'), "
                      "('Adelaide', 'Dr. Watson', 'The Red Room', '1892-05-23'), "
                      "('Sir Charles', 'The Hound', 'Baskerville Hall', '1901-09-17');";
    
    char *err_msg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    check_sqlite_error(rc, db);
}

void query_data(sqlite3 *db, const char *suspect) {
    sqlite3_stmt *stmt;
    const char *sql = "SELECT Victim, Location, Date FROM Murders WHERE Suspect = ?;";
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    check_sqlite_error(rc, db);
    
    sqlite3_bind_text(stmt, 1, suspect, -1, SQLITE_STATIC);

    printf("Details of the incidents involving suspect: %s\n", suspect);
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *victim = (const char *)sqlite3_column_text(stmt, 0);
        const char *location = (const char *)sqlite3_column_text(stmt, 1);
        const char *date = (const char *)sqlite3_column_text(stmt, 2);
        printf("Victim: %s | Location: %s | Date: %s\n", victim, location, date);
    }

    sqlite3_finalize(stmt);
}

int main() {
    sqlite3 *db;
    int rc = sqlite3_open("murder_mystery.db", &db);
    check_sqlite_error(rc, db);

    create_table(db);
    insert_data(db);

    char suspect[100];
    printf("Enter the name of the suspect to investigate: ");
    fgets(suspect, sizeof(suspect), stdin);
    suspect[strcspn(suspect, "\n")] = 0; // Remove newline character

    query_data(db, suspect);

    sqlite3_close(db);
    return 0;
}