//Falcon-180B DATASET v1.0 Category: Database querying ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_SQL_LENGTH 1024

typedef struct {
    char *name;
    int age;
} Person;

static int callback(void *data, int argc, char **argv, char **azColName) {
    Person *person = (Person *) data;
    if (argc == 2) {
        person->name = argv[0]? strdup(argv[0]) : NULL;
        person->age = atoi(argv[1]);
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

    char sql[MAX_SQL_LENGTH];
    snprintf(sql, MAX_SQL_LENGTH, "CREATE TABLE IF NOT EXISTS people (name TEXT, age INTEGER);");
    char *errMsg = 0;
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Table created successfully\n");
    }

    Person person = { 0 };
    snprintf(sql, MAX_SQL_LENGTH, "INSERT INTO people (name, age) VALUES ('John Doe', 30);");
    rc = sqlite3_exec(db, sql, callback, &person, &errMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Record inserted successfully\n");
    }

    snprintf(sql, MAX_SQL_LENGTH, "SELECT * FROM people;");
    rc = sqlite3_exec(db, sql, callback, &person, &errMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Record fetched successfully\n");
        fprintf(stdout, "Name: %s, Age: %d\n", person.name, person.age);
    }

    sqlite3_close(db);
    return 0;
}