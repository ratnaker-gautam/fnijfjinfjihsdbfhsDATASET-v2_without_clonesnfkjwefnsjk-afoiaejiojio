//Falcon-180B DATASET v1.0 Category: Database querying ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sqlite3.h>

static int callback(void* not_used, int argc, char** argv, char** colname)
{
    for (int i = 0; i < argc; i++)
    {
        printf("%s = %s\n", colname[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

int main(int argc, char* argv[])
{
    sqlite3* db;
    char* errMsg = 0;
    int rc;

    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s DATABASE\n", argv[0]);
        return 1;
    }

    rc = sqlite3_open(argv[1], &db);

    if (rc)
    {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    char sql[1024];
    snprintf(sql, sizeof(sql), "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT, email TEXT);");
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);

    if (rc!= SQLITE_OK)
    {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    snprintf(sql, sizeof(sql), "INSERT INTO users (name, email) VALUES ('John Doe', 'john@example.com');");
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);

    if (rc!= SQLITE_OK)
    {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    snprintf(sql, sizeof(sql), "SELECT * FROM users;");
    rc = sqlite3_exec(db, sql, callback, 0, &errMsg);

    if (rc!= SQLITE_OK)
    {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    sqlite3_close(db);
    return 0;
}