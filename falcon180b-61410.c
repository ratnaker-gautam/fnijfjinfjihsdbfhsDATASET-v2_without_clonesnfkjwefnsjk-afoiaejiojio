//Falcon-180B DATASET v1.0 Category: Database querying ; Style: futuristic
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

void createTable(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS users("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "name TEXT NOT NULL,"
                      "age INTEGER NOT NULL);";
    char *errMsg = 0;
    if (sqlite3_exec(db, sql, 0, 0, &errMsg)!= SQLITE_OK) {
        printf("Error creating table: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Table created successfully\n");
    }
}

void insertUser(sqlite3 *db, char *name, int age) {
    char sql[100];
    sprintf(sql, "INSERT INTO users(name, age) VALUES('%s', %d);", name, age);
    char *errMsg = 0;
    if (sqlite3_exec(db, sql, 0, 0, &errMsg)!= SQLITE_OK) {
        printf("Error inserting user: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("User inserted successfully\n");
    }
}

void queryUsers(sqlite3 *db) {
    char sql[50];
    sprintf(sql, "SELECT * FROM users;");
    char *errMsg = 0;
    if (sqlite3_exec(db, sql, callback, 0, &errMsg)!= SQLITE_OK) {
        printf("Error querying users: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

int main() {
    sqlite3 *db;
    int rc;

    rc = sqlite3_open("test.db", &db);

    if (rc) {
        printf("Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    createTable(db);
    insertUser(db, "John Doe", 30);
    queryUsers(db);

    sqlite3_close(db);
    return 0;
}