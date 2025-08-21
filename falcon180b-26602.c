//Falcon-180B DATASET v1.0 Category: Database querying ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define DATABASE "example.db"
#define CREATE_TABLE_SQL "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT, age INTEGER);"
#define INSERT_DATA_SQL "INSERT INTO users (name, age) VALUES (?,?);"
#define SELECT_DATA_SQL "SELECT * FROM users;"
#define DELETE_DATA_SQL "DELETE FROM users WHERE id =?;"

static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_open(DATABASE, &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    char *sql = CREATE_TABLE_SQL;
    rc = sqlite3_exec(db, sql, NULL, NULL, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        printf("Table created successfully\n");
    }

    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, INSERT_DATA_SQL, -1, &stmt, NULL);

    char *name = "John Doe";
    int age = 30;

    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, age);

    rc = sqlite3_step(stmt);

    if (rc!= SQLITE_DONE) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    } else {
        printf("Data inserted successfully\n");
    }

    rc = sqlite3_finalize(stmt);

    sqlite3_close(db);

    return 0;
}