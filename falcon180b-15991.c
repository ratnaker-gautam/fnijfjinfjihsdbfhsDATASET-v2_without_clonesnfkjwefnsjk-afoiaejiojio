//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DATABASE "cyberpunk.db"
#define TABLE_NAME "hacker_data"
#define NUM_COLUMNS 4

static char *sql = "CREATE TABLE IF NOT EXISTS " TABLE_NAME " ("
                    "name TEXT,"
                    "age INTEGER,"
                    "skill TEXT,"
                    "location TEXT);";

static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_open(DATABASE, &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    rc = sqlite3_exec(db, sql, NULL, NULL, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        printf("Table created successfully\n");
    }

    char *sql_insert = "INSERT INTO " TABLE_NAME " (name, age, skill, location) VALUES ('Neo', 25, 'Hacking', 'The Matrix');";
    char *sql_select = "SELECT * FROM " TABLE_NAME;

    rc = sqlite3_exec(db, sql_insert, NULL, NULL, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        printf("Data inserted successfully\n");
    }

    rc = sqlite3_exec(db, sql_select, callback, NULL, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        printf("Data retrieved successfully\n");
    }

    sqlite3_close(db);
    return 0;
}