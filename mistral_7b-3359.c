//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_COLUMNS 100
#define MAX_LENGTH 255

typedef struct {
    char name[MAX_LENGTH];
    int age;
    double height;
} Person;

static int callback(void *data, int argc, char **argv, char **azColName) {
    Person *person = (Person *)data;
    for (int i = 0; i < argc; i++) {
        strcpy(person->name, azColName[i]);
        if (strcmp(azColName[i], "age") == 0)
            person->age = atoi(argv[i]);
        else if (strcmp(azColName[i], "height") == 0)
            person->height = atof(argv[i]);
    }
    return 0;
}

int main(int argc, char **argv) {
    sqlite3 *db;
    Person person;
    char *errMsg = 0;
    int rc;

    rc = sqlite3_open("people.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    const char *sql = "SELECT name, age, height FROM people ORDER BY height DESC";

    rc = sqlite3_exec(db, sql, callback, &person, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Name: %s, Age: %d, Height: %.2f\n", person.name, person.age, person.height);
    }

    sqlite3_close(db);
    return 0;
}

/* Ken Thompson style comment */
/* This is a C program that opens a SQLite database named people.db, */
/* queries it for the name, age, and height of people in ascending order */
/* of height, and prints the result to the console. */