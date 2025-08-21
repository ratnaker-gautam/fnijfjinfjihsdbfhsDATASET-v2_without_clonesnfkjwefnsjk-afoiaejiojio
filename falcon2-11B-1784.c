//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Open database connection
int dbOpen(sqlite3 *db, const char *dbName) {
    int rc = sqlite3_open(dbName, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return rc;
    }
    return 0;
}

// Execute SQL statement
int dbExec(sqlite3 *db, const char *sql) {
    int rc = sqlite3_exec(db, sql, 0, 0, 0);
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        return rc;
    }
    return 0;
}

// Execute SQL statement and get result
int dbExecGet(sqlite3 *db, const char *sql, void **result) {
    int rc = sqlite3_exec(db, sql, result, 0, 0);
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        return rc;
    }
    return 0;
}

// Get database row count
int dbGetRowCount(sqlite3 *db, const char *sql) {
    int rc = sqlite3_exec(db, sql, 0, 0, 0);
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        return rc;
    }
    return sqlite3_changes(db);
}

// Close database connection
void dbClose(sqlite3 *db) {
    int rc = sqlite3_close(db);
    if (rc) {
        fprintf(stderr, "Can't close database: %s\n", sqlite3_errmsg(db));
    }
}

int main() {
    sqlite3 *db;
    int rc;
    const char *sql = "SELECT * FROM people";

    rc = dbOpen(&db, "people.db");
    if (rc) {
        printf("Can't open database: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    // Execute SQL statement
    rc = dbExec(db, sql);
    if (rc) {
        printf("SQL error: %s\n", sqlite3_errmsg(db));
        dbClose(db);
        return rc;
    }

    // Get result
    sqlite3_stmt *stmt;
    int col;
    rc = dbExecGet(db, "SELECT rowid, * FROM people", &stmt);
    if (rc) {
        printf("SQL error: %s\n", sqlite3_errmsg(db));
        dbClose(db);
        return rc;
    }

    // Print result
    int i, n;
    char *rowid, *first, *last;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        n = sqlite3_column_count(stmt);
        rowid = (char *)sqlite3_column_text(stmt, 0);
        first = (char *)sqlite3_column_text(stmt, 1);
        last = (char *)sqlite3_column_text(stmt, 2);
        printf("%s, %s, %s\n", rowid, first, last);
    }

    // Clean up
    dbClose(db);
    sqlite3_finalize(stmt);
    return 0;
}