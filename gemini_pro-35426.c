//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Define the database file
#define DATABASE_FILE "mydb.db"

// Define the SQL query
#define SQL_QUERY "SELECT * FROM users WHERE name LIKE ?;"

int main()
{
    // Open the database file
    sqlite3 *db;
    int rc = sqlite3_open(DATABASE_FILE, &db);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the SQL statement
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, SQL_QUERY, -1, &stmt, NULL);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Bind the parameter to the SQL statement
    const char *name = "John%";
    rc = sqlite3_bind_text(stmt, 1, name, -1, NULL);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Cannot bind parameter: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Execute the SQL statement
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        // Get the column values
        int id = sqlite3_column_int(stmt, 0);
        const char *name = (const char *)sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);

        // Print the column values
        printf("ID: %d, Name: %s, Age: %d\n", id, name, age);
    }

    if (rc != SQLITE_DONE)
    {
        fprintf(stderr, "Cannot execute statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Finalize the SQL statement
    sqlite3_finalize(stmt);

    // Close the database file
    sqlite3_close(db);

    return 0;
}