//Falcon-180B DATASET v1.0 Category: Database querying ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function prototypes
static int callback(void *data, int argc, char **argv, char **azColName);

int main()
{
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_open("test.db", &db);

    if( rc )
    {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create table
    char *sql = "CREATE TABLE IF NOT EXISTS users(" \
                "id INTEGER PRIMARY KEY AUTOINCREMENT," \
                "name TEXT NOT NULL," \
                "age INTEGER NOT NULL);";

    rc = sqlite3_exec(db, sql, NULL, NULL, &zErrMsg);

    if( rc!= SQLITE_OK )
    {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }
    else
    {
        fprintf(stdout, "Table created successfully\n");
    }

    // Insert data
    char *insert_sql = "INSERT INTO users(name, age) VALUES('John', 30);";
    rc = sqlite3_exec(db, insert_sql, NULL, NULL, &zErrMsg);

    if( rc!= SQLITE_OK )
    {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }
    else
    {
        fprintf(stdout, "Data inserted successfully\n");
    }

    // Query data
    char *query_sql = "SELECT * FROM users;";
    rc = sqlite3_exec(db, query_sql, callback, NULL, &zErrMsg);

    if( rc!= SQLITE_OK )
    {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }
    else
    {
        fprintf(stdout, "Data queried successfully\n");
    }

    sqlite3_close(db);
    return 0;
}

static int callback(void *data, int argc, char **argv, char **azColName)
{
    int i;

    for(i = 0; i < argc; i++)
    {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }

    printf("\n");

    return 0;
}