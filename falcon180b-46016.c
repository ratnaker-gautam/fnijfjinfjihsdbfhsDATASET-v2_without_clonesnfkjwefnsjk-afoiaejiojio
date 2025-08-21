//Falcon-180B DATASET v1.0 Category: Database querying ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_SQL_STATEMENT 1024

static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

int main() {
    sqlite3 *db;
    char sql[MAX_SQL_STATEMENT];
    char *zErrMsg = 0;
    int rc;

    // Open the database
    rc = sqlite3_open("example.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create a table
    snprintf(sql, MAX_SQL_STATEMENT,
            "CREATE TABLE IF NOT EXISTS users ("
            "id INTEGER PRIMARY KEY,"
            "name TEXT NOT NULL,"
            "age INTEGER NOT NULL"
            ");");
    rc = sqlite3_exec(db, sql, 0, 0, &zErrMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    // Insert some data
    snprintf(sql, MAX_SQL_STATEMENT,
            "INSERT INTO users (name, age) VALUES ('John', 30);");
    rc = sqlite3_exec(db, sql, 0, 0, &zErrMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    snprintf(sql, MAX_SQL_STATEMENT,
            "INSERT INTO users (name, age) VALUES ('Jane', 25);");
    rc = sqlite3_exec(db, sql, 0, 0, &zErrMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    // Query the data
    snprintf(sql, MAX_SQL_STATEMENT, "SELECT * FROM users;");
    rc = sqlite3_exec(db, sql, callback, 0, &zErrMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    // Close the database
    sqlite3_close(db);
    return 0;
}