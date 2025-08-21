//Falcon-180B DATASET v1.0 Category: Database querying ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

void execute_sql(sqlite3 *db, char *sql) {
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_exec(db, sql, callback, 0, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        fprintf(stdout, "SQL executed successfully\n");
    }
}

int main() {
    sqlite3 *db;
    int rc;

    rc = sqlite3_open("test.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    } else {
        fprintf(stdout, "Opened database successfully\n");
    }

    // Create table
    char *sql = "CREATE TABLE IF NOT EXISTS users("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                    "name TEXT NOT NULL,"
                    "age INTEGER NOT NULL)";

    execute_sql(db, sql);

    // Insert records
    sql = "INSERT INTO users(name, age) VALUES('John', 30)";
    execute_sql(db, sql);

    sql = "INSERT INTO users(name, age) VALUES('Jane', 28)";
    execute_sql(db, sql);

    // Update record
    sql = "UPDATE users SET age = 31 WHERE name = 'John'";
    execute_sql(db, sql);

    // Delete record
    sql = "DELETE FROM users WHERE name = 'Jane'";
    execute_sql(db, sql);

    // Select records
    sql = "SELECT * FROM users";
    execute_sql(db, sql);

    // Close database
    sqlite3_close(db);

    return 0;
}