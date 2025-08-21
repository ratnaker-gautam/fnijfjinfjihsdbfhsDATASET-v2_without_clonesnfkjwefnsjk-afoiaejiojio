//Falcon-180B DATASET v1.0 Category: Database querying ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_NAME_LEN 50
#define MAX_QUERY_LEN 100
#define MAX_ROWS 100
#define MAX_COLS 10

typedef struct {
    char name[MAX_NAME_LEN];
    int id;
} Person;

int callback(void *data, int argc, char **argv, char **azColName) {
    Person *person = (Person *)data;
    int i = 0;
    while (i < argc) {
        if (strcmp(azColName[i], "name") == 0) {
            strcpy(person->name, argv[i]? argv[i] : "");
        } else if (strcmp(azColName[i], "id") == 0) {
            person->id = atoi(argv[i]);
        }
        i++;
    }
    return 0;
}

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_open("test.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    char *sql = "CREATE TABLE IF NOT EXISTS people (name TEXT, id INTEGER);";
    char *errMsg = 0;
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    Person people[MAX_ROWS];
    int numRows = 0;

    char query[MAX_QUERY_LEN];
    sprintf(query, "SELECT * FROM people;");
    rc = sqlite3_exec(db, query, callback, (void *)people, &errMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    for (int i = 0; i < numRows; i++) {
        printf("Name: %s, ID: %d\n", people[i].name, people[i].id);
    }

    sqlite3_close(db);
    return 0;
}