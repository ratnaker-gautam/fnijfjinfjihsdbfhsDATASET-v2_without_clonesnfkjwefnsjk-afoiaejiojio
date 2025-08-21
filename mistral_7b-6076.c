//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <math.h>

#define DB_NAME "numbers.db"

static int callback(void *NotUsed, int argc, char **argv, char **azColName) {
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

    rc = sqlite3_open(DB_NAME, &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    char sql[100];

    snprintf(sql, sizeof(sql), "CREATE TABLE IF NOT EXISTS numbers (" \
                                 "number REAL);");

    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    int num_entries = 10;
    double num;

    for (int i = 0; i < num_entries; i++) {
        num = sqrt(i + 1.0);
        snprintf(sql, sizeof(sql), "INSERT INTO numbers (number) VALUES (%f);", num);
        rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
        if (rc != SQLITE_OK) {
            fprintf(stderr, "SQL error: %s\n", errMsg);
            sqlite3_free(errMsg);
        }
    }

    snprintf(sql, sizeof(sql), "SELECT number FROM numbers WHERE number > (SELECT sqrt(?) FROM numbers);", sqrt(10.0));

    rc = sqlite3_exec(db, sql, callback, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    sqlite3_close(db);

    return 0;
}