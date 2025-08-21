//Falcon-180B DATASET v1.0 Category: Database querying ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_SQL_LENGTH 1024

// Function prototypes
int execute_query(sqlite3 *db, const char *sql);
int create_table(sqlite3 *db);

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

    create_table(db);

    char *sql = "INSERT INTO employees (name, age, department) VALUES ('John', 30, 'IT')";
    rc = execute_query(db, sql);

    sqlite3_close(db);

    return 0;
}

int execute_query(sqlite3 *db, const char *sql) {
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_exec(db, sql, NULL, NULL, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        fprintf(stdout, "Query executed successfully\n");
    }

    return rc;
}

int create_table(sqlite3 *db) {
    char *zErrMsg = 0;
    int rc;
    const char *sql = "CREATE TABLE IF NOT EXISTS employees (\n"
                      "    id INTEGER PRIMARY KEY,\n"
                      "    name TEXT NOT NULL,\n"
                      "    age INTEGER NOT NULL,\n"
                      "    department TEXT NOT NULL\n"
                      ");";

    rc = sqlite3_exec(db, sql, NULL, NULL, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        fprintf(stdout, "Table created successfully\n");
    }

    return rc;
}