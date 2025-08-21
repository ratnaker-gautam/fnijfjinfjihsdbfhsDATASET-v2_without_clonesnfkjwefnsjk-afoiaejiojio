//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// A visionary database querying example program.

// This program will connect to a database and execute a query.
// The results of the query will be printed to the console.

// The database we will be connecting to is called "test.db".
// The table we will be querying is called "people".

int main()
{
    // The database connection.
    sqlite3 *db;

    // The SQL statement we will be executing.
    char *sql = "SELECT * FROM people";

    // The prepared statement.
    sqlite3_stmt *stmt;

    // The error message.
    char *errMsg = 0;

    // The number of rows returned by the query.
    int nrows;

    // The number of columns returned by the query.
    int ncols;

    // The index of the current row.
    int i;

    // The index of the current column.
    int j;

    // Open the database.
    if (sqlite3_open("test.db", &db))
    {
        fprintf(stderr, "Could not open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Prepare the statement.
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL))
    {
        fprintf(stderr, "Could not prepare statement: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Execute the statement.
    if (sqlite3_step(stmt) != SQLITE_ROW)
    {
        fprintf(stderr, "Could not execute statement: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Get the number of rows returned by the query.
    nrows = sqlite3_column_count(stmt);

    // Get the number of columns returned by the query.
    ncols = sqlite3_column_count(stmt);

    // Print the results of the query.
    for (i = 0; i < nrows; i++)
    {
        for (j = 0; j < ncols; j++)
        {
            printf("%s\t", sqlite3_column_text(stmt, j));
        }
        printf("\n");
    }

    // Finalize the statement.
    sqlite3_finalize(stmt);

    // Close the database.
    sqlite3_close(db);

    return 0;
}