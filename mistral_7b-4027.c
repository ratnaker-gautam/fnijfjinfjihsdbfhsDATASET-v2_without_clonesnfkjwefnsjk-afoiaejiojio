//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define TABLE_NAME "DreamsOfTheMadHatter"
#define COLUMN_NAME_1 "TeaTime"
#define COLUMN_NAME_2 "CaterpillarWords"
#define COLUMN_NAME_3 "MadHatterThoughts"
#define NUM_COLUMNS 3

void callback(void *notUsed, int argc, char **argv, char **azColName) {
    int i;
    for (i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
}

int main(void) {
    sqlite3 *db;
    char *errMsg = 0;
    int rc;

    rc = sqlite3_open("SurrealDatabase.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    char *sql = "CREATE TABLE IF NOT EXISTS " TABLE_NAME " (" COLUMN_NAME_1 " INTEGER," COLUMN_NAME_2 " TEXT," COLUMN_NAME_3 " TEXT);";

    rc = sqlite3_exec(db, sql, callback, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    sql = "INSERT INTO " TABLE_NAME " VALUES (12, 'DrinkMe', 'I speak only in riddles');";

    rc = sqlite3_exec(db, sql, callback, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    sql = "INSERT INTO " TABLE_NAME " VALUES (7, 'EatMe', 'Time is a dream that does not end');";

    rc = sqlite3_exec(db, sql, callback, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    sql = "SELECT " COLUMN_NAME_1 ", " COLUMN_NAME_2 ", " COLUMN_NAME_3 " FROM " TABLE_NAME ";";

    rc = sqlite3_exec(db, sql, callback, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    sqlite3_close(db);

    return 0;
}