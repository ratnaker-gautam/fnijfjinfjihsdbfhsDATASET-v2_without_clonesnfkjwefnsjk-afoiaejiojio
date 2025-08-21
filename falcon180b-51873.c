//Falcon-180B DATASET v1.0 Category: Database querying ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

#define MAX_SQL_STATEMENT 1024

typedef struct {
    char *name;
    int age;
    char *email;
} Person;

static int callback(void *data, int argc, char **argv, char **azColName) {
    Person *person = (Person *) data;
    person->name = argv[0]? strdup(argv[0]) : NULL;
    person->age = atoi(argv[1]);
    person->email = argv[2]? strdup(argv[2]) : NULL;
    return 0;
}

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_open("test.db", &db);
    if( rc ){
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    char sql[MAX_SQL_STATEMENT];
    sprintf(sql, "CREATE TABLE IF NOT EXISTS people (name TEXT, age INTEGER, email TEXT);");
    char *errMsg = 0;
    rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);
    if( rc!= SQLITE_OK ){
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    Person person;
    memset(&person, 0, sizeof(person));
    sprintf(sql, "INSERT INTO people VALUES ('John Doe', %d, 'john.doe@example.com');", 30);
    rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);
    if( rc!= SQLITE_OK ){
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    sprintf(sql, "SELECT * FROM people;");
    rc = sqlite3_exec(db, sql, callback, &person, &errMsg);
    if( rc!= SQLITE_OK ){
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Name: %s, Age: %d, Email: %s\n", person.name, person.age, person.email);
    }

    sqlite3_close(db);
    return 0;
}