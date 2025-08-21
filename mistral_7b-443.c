//MISTRAL-7B DATASET v1.0 Category: Database Indexing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main(void) {
    sqlite3 *db;
    int rc;

    rc = sqlite3_open("myDatabase.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    const char *sql_create = "CREATE TABLE IF NOT EXISTS students ("
                              "rollno INT PRIMARY KEY,"
                              "name TEXT NOT NULL,"
                              "age INT,"
                              "marks INT);";

    const char *sql_index = "CREATE INDEX IF NOT EXISTS rollno_idx ON students (rollno);";

    rc = sqlite3_exec(db, sql_create, 0, 0, 0);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    const char *sql_insert[] = {
        "INSERT INTO students (rollno, name, age, marks) VALUES (1, 'John Doe', 20, 85);",
        "INSERT INTO students (rollno, name, age, marks) VALUES (2, 'Jane Doe', 22, 90);",
        "INSERT INTO students (rollno, name, age, marks) VALUES (3, 'Bob Smith', 25, 75);",
        NULL
    };

    rc = sqlite3_exec(db, sql_insert, 0, 0, 0);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    printf("Table created and records inserted successfully.\n");
    sqlite3_close(db);

    return 0;
}