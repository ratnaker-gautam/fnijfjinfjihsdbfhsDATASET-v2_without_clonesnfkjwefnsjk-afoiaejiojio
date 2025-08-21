//Falcon-180B DATASET v1.0 Category: Database querying ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DATABASE "example.db"

typedef struct {
    char name[50];
    int age;
    char gender[10];
} Person;

static int callback(void *data, int argc, char **argv, char **azColName) {
    Person *person = (Person*) data;
    strcpy(person->name, argv[0]? argv[0] : "NULL");
    person->age = atoi(argv[1]);
    strcpy(person->gender, argv[2]? argv[2] : "NULL");
    return 0;
}

int main() {
    sqlite3 *db;
    char *errMsg = 0;
    int rc;

    rc = sqlite3_open(DATABASE, &db);

    if(rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    char *sql = "CREATE TABLE IF NOT EXISTS people (name TEXT, age INTEGER, gender TEXT)";
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);

    if(rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Table created successfully\n");
    }

    Person person = {"John", 25, "Male"};
    char *name = person.name;
    int age = person.age;
    char *gender = person.gender;

    sql = "INSERT INTO people (name, age, gender) VALUES (?,?,?)";
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);

    if(rc!= SQLITE_OK) {
        fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, age);
    sqlite3_bind_text(stmt, 3, gender, -1, SQLITE_TRANSIENT);

    rc = sqlite3_step(stmt);

    if(rc!= SQLITE_DONE) {
        fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(db));
    } else {
        fprintf(stdout, "Data inserted successfully\n");
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}