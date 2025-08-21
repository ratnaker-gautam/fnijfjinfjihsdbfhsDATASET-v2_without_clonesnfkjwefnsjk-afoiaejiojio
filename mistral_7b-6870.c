//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define MAX_NAME_LENGTH 50
#define MAX_ID_LENGTH 10

// Create a callback function to print query results
static int callback(void *data, int argc, char **argv, char **azColName) {
    int i;
    for (i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
}

int main(void) {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;
    char sql[100];

    // Open database
    rc = sqlite3_open("studentsDB.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create table
    sprintf(sql, "CREATE TABLE IF NOT EXISTS students ("
                 "id INT PRIMARY KEY,"
                 "name TEXT NOT NULL);");
    rc = sqlite3_exec(db, sql, 0, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return 1;
    }

    // Insert some records
    sprintf(sql, "INSERT INTO students (id, name) VALUES (1, 'John Doe');");
    rc = sqlite3_exec(db, sql, 0, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return 1;
    }

    sprintf(sql, "INSERT INTO students (id, name) VALUES (2, 'Jane Doe');");
    rc = sqlite3_exec(db, sql, 0, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return 1;
    }

    // Query specific records
    sprintf(sql, "SELECT * FROM students WHERE name LIKE '%Doe%';");
    rc = sqlite3_exec(db, sql, callback, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return 1;
    }

    // Close database
    sqlite3_close(db);
    return 0;
}