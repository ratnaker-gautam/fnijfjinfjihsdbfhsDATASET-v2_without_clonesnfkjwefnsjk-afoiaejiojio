//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Open the database and execute the query
static int query_database(sqlite3 *db, const char *query, int (*callback)(void *, int, char **, char **))
{
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_exec(db, query, callback, 0, &zErrMsg);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        return 1;
    }

    return 0;
}

// Callback function to print the results of the query
static int print_results(void *data, int argc, char **argv, char **azColName)
{
    int i;

    for (i = 0; i < argc; i++)
    {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }

    printf("\n");

    return 0;
}

int main(int argc, char *argv[])
{
    sqlite3 *db;
    char *query;
    int rc;

    // Open the database
    rc = sqlite3_open("test.db", &db);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the query
    query = sqlite3_mprintf("SELECT * FROM people WHERE name LIKE '%%s%%'", argv[1]);

    // Execute the query
    rc = query_database(db, query, print_results);
    if (rc != 0)
    {
        sqlite3_close(db);
        return 1;
    }

    // Close the database
    sqlite3_close(db);

    return 0;
}