//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main()
{
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    // Open database
    rc = sqlite3_open("example.db", &db);
    if (rc)
    {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create table
    rc = sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS romeo (name TEXT, age INTEGER)", 0, 0, &zErrMsg);
    if (rc!= SQLITE_OK)
    {
        fprintf(stderr, "Can't create table: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        return 1;
    }

    // Insert data
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, "INSERT INTO romeo (name, age) VALUES (?,?)", -1, &stmt, 0);
    if (rc!= SQLITE_OK)
    {
        fprintf(stderr, "Can't prepare statement: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    sqlite3_bind_text(stmt, 1, "Romeo", -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, 25);

    rc = sqlite3_step(stmt);
    if (rc!= SQLITE_DONE)
    {
        fprintf(stderr, "Can't execute statement: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    sqlite3_finalize(stmt);

    // Retrieve data
    rc = sqlite3_prepare_v2(db, "SELECT * FROM romeo", -1, &stmt, 0);
    if (rc!= SQLITE_OK)
    {
        fprintf(stderr, "Can't prepare statement: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        printf("%s (%d)\n", sqlite3_column_text(stmt, 0), sqlite3_column_int(stmt, 1));
    }

    sqlite3_finalize(stmt);

    // Close database
    rc = sqlite3_close(db);
    if (rc)
    {
        fprintf(stderr, "Can't close database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    return 0;
}