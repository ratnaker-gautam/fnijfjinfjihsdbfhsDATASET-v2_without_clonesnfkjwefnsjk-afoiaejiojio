//Falcon-180B DATASET v1.0 Category: Database querying ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_NAME_LEN 50
#define MAX_QUERY_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} Person;

static int callback(void *data, int argc, char **argv, char **azColName) {
    Person *person = (Person *)data;
    person->age = atoi(argv[1]);
    return 0;
}

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;
    char sql[MAX_QUERY_LEN];

    rc = sqlite3_open("test.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    fprintf(stdout, "Creating table...\n");
    snprintf(sql, sizeof(sql), "CREATE TABLE IF NOT EXISTS people (name TEXT, age INTEGER);");
    rc = sqlite3_exec(db, sql, NULL, NULL, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        fprintf(stdout, "Table created successfully\n");
    }

    Person person;
    strcpy(person.name, "John");
    person.age = 25;

    snprintf(sql, sizeof(sql), "INSERT INTO people VALUES ('%s', %d);", person.name, person.age);
    rc = sqlite3_exec(db, sql, NULL, NULL, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        fprintf(stdout, "Data inserted successfully\n");
    }

    snprintf(sql, sizeof(sql), "SELECT * FROM people;");

    rc = sqlite3_exec(db, sql, callback, &person, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        fprintf(stdout, "Data retrieved successfully\n");
        fprintf(stdout, "Name: %s\n", person.name);
        fprintf(stdout, "Age: %d\n", person.age);
    }

    sqlite3_close(db);
    return 0;
}