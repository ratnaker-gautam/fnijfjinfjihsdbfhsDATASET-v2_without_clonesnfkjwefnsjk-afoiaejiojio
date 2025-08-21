//Falcon-180B DATASET v1.0 Category: Database querying ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define MAX_SQL_LENGTH 1024

typedef struct {
    char *name;
    int age;
} Person;

static int callback(void *data, int argc, char **argv, char **azColName) {
    Person *person = (Person *)data;
    if (argc == 2) {
        person->name = argv[0]? strdup(argv[0]) : NULL;
        person->age = atoi(argv[1]);
    }
    return 0;
}

static char *sql_error(sqlite3 *db) {
    char *errMsg = (char *)sqlite3_errmsg(db);
    fprintf(stderr, "SQL error: %s\n", errMsg);
    sqlite3_free(errMsg);
    return NULL;
}

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_open("test.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sql_error(db));
        sqlite3_close(db);
        return 1;
    }

    char *sql = "CREATE TABLE IF NOT EXISTS people (name TEXT, age INTEGER);";
    char *errMsg = sqlite3_exec(db, sql, NULL, 0, &zErrMsg);
    if (errMsg!= NULL) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        sqlite3_close(db);
        return 1;
    }

    Person person = {NULL, 0};
    sql = "INSERT INTO people VALUES ('John', 30);";
    errMsg = sqlite3_exec(db, sql, callback, &person, &zErrMsg);
    if (errMsg!= NULL) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        sqlite3_close(db);
        return 1;
    }

    sql = "SELECT * FROM people;";
    errMsg = sqlite3_exec(db, sql, callback, &person, &zErrMsg);
    if (errMsg!= NULL) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        sqlite3_close(db);
        return 1;
    }

    printf("Name: %s, Age: %d\n", person.name, person.age);

    sqlite3_close(db);
    return 0;
}