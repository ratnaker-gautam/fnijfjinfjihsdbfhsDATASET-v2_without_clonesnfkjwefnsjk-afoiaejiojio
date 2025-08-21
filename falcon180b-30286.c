//Falcon-180B DATASET v1.0 Category: Database querying ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_SQL_STATEMENT_LEN 1024
#define MAX_SQL_STATEMENT_NUM 10

static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

int main(int argc, char *argv[]) {
    sqlite3 *db;
    char sql[MAX_SQL_STATEMENT_LEN];
    int rc;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s DATABASE\n", argv[0]);
        exit(1);
    }

    rc = sqlite3_open(argv[1], &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    printf("Enter SQL statements. Type '.quit' to exit.\n");

    while (1) {
        fgets(sql, MAX_SQL_STATEMENT_LEN, stdin);
        if (strcmp(sql, ".quit") == 0) {
            break;
        }

        char *errMsg = 0;
        rc = sqlite3_exec(db, sql, callback, 0, &errMsg);

        if (rc!= SQLITE_OK) {
            fprintf(stderr, "SQL error: %s\n", errMsg);
            sqlite3_free(errMsg);
        }
    }

    sqlite3_close(db);
    return 0;
}