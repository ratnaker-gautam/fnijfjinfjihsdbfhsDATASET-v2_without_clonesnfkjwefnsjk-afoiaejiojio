//Falcon-180B DATASET v1.0 Category: Database querying ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sqlite3.h>

#define MAX_SQL_LENGTH 1024
#define MAX_VALUE_LENGTH 1024

static char *sql = NULL;
static int sql_len = 0;

static char *errMsg = NULL;

static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

static void execSql(sqlite3 *db, const char *sql) {
    char *errMsg = NULL;
    int ret = sqlite3_exec(db, sql, callback, NULL, &errMsg);
    if (ret!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

static void appendSql(const char *sql) {
    if (sql_len + strlen(sql) >= MAX_SQL_LENGTH) {
        fprintf(stderr, "SQL too long\n");
        exit(1);
    }
    sql_len += strlen(sql);
    sql = realloc(sql, sql_len + 1);
    strcat(sql, sql);
}

static void appendValue(const char *value) {
    if (sql_len + strlen(value) + 2 >= MAX_SQL_LENGTH) {
        fprintf(stderr, "Value too long\n");
        exit(1);
    }
    sql_len += strlen(value) + 2;
    sql = realloc(sql, sql_len + 1);
    strcat(sql, "'");
    strcat(sql, value);
    strcat(sql, "'");
}

int main() {
    sqlite3 *db;
    int ret;

    ret = sqlite3_open("test.db", &db);
    if (ret) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT);", NULL, NULL, &errMsg);
    if (errMsg) {
        fprintf(stderr, "Create table error: %s\n", errMsg);
        exit(1);
    }

    appendSql("INSERT INTO users (name) VALUES (");
    appendValue("John");
    appendSql("), (");
    appendValue("Jane");
    appendSql("), (");
    appendValue("Doe");
    appendSql(");");

    execSql(db, sql);

    sqlite3_close(db);

    free(sql);
    free(errMsg);

    return 0;
}