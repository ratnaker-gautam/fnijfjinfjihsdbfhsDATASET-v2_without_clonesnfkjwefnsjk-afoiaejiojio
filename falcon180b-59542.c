//Falcon-180B DATASET v1.0 Category: Database querying ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

void execute_query(sqlite3 *db, const char *sql) {
    char *zErrMsg = 0;
    int rc = sqlite3_exec(db, sql, callback, 0, &zErrMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }
}

int main() {
    sqlite3 *db;
    int rc;

    rc = sqlite3_open("test.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create table
    char *sql = "CREATE TABLE IF NOT EXISTS users ("
                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                "name TEXT NOT NULL,"
                "age INTEGER NOT NULL);";
    execute_query(db, sql);

    // Insert data
    sql = "INSERT INTO users (name, age) VALUES ('John', 30);";
    execute_query(db, sql);
    sql = "INSERT INTO users (name, age) VALUES ('Jane', 25);";
    execute_query(db, sql);

    // Update data
    sql = "UPDATE users SET age = 31 WHERE name = 'John';";
    execute_query(db, sql);

    // Delete data
    sql = "DELETE FROM users WHERE name = 'Jane';";
    execute_query(db, sql);

    // Select data
    sql = "SELECT * FROM users;";
    execute_query(db, sql);

    sqlite3_close(db);
    return 0;
}