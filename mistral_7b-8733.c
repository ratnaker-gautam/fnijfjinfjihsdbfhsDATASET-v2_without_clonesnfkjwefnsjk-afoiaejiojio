//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define MAX_ROWS 10
#define MAX_COLUMNS 5

typedef struct {
    char name[MAX_COLUMNS];
    int age;
} Person;

static int callback(void *NotUsed, int argc, char **argv, char **azColName) {
    int i;
    Person *p = (Person *) malloc(sizeof(Person));

    for (i = 0; i < argc; i++) {
        if (i == 0)
            strcpy(p->name, argv[i]);
        else if (i == 1)
            p->age = atoi(argv[i]);
    }

    printf("%s (%d years old)\n", p->name, p->age);
    free(p);

    return 0;
}

int main(void) {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_open("test.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    rc = sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS people (name TEXT, age INTEGER)", 0, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    rc = sqlite3_exec(db, "INSERT INTO people VALUES ('John Doe', 30)", 0, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    rc = sqlite3_exec(db, "SELECT name, age FROM people", callback, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    sqlite3_close(db);

    return 0;
}