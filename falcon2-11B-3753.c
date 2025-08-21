//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_LENGTH 100
#define MAX_QUERIES 10

int main(int argc, char *argv[])
{
    char *dbfile = argv[1];
    sqlite3 *db;
    sqlite3_stmt *stmt;

    if (sqlite3_open(dbfile, &db)!= SQLITE_OK)
    {
        fprintf(stderr, "Error opening database\n");
        return 1;
    }

    if (sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)", NULL, NULL, NULL)!= SQLITE_OK)
    {
        fprintf(stderr, "Error creating table\n");
        return 1;
    }

    for (int i = 0; i < MAX_QUERIES; i++)
    {
        char query[MAX_LENGTH];
        int rc = sqlite3_prepare_v2(db, "SELECT * FROM users WHERE name =?", MAX_LENGTH, &stmt, NULL);

        if (rc!= SQLITE_OK)
        {
            fprintf(stderr, "Error preparing statement\n");
            return 1;
        }

        char name[MAX_LENGTH];
        printf("Enter a name to search for: ");
        fgets(name, MAX_LENGTH, stdin);

        if (sqlite3_bind_text(stmt, 1, name, -1, NULL)!= SQLITE_OK)
        {
            fprintf(stderr, "Error binding name\n");
            return 1;
        }

        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            printf("Name: %s, Age: %d\n", sqlite3_column_text(stmt, 0), sqlite3_column_int(stmt, 2));
        }
        else
        {
            printf("No matching records found\n");
        }

        if (sqlite3_finalize(stmt)!= SQLITE_OK)
        {
            fprintf(stderr, "Error finalizing statement\n");
            return 1;
        }
    }

    sqlite3_close(db);
    return 0;
}