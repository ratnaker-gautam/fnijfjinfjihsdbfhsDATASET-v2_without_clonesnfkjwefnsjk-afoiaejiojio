//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main()
{
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int rc;
    const char *sql;
    char *zErrMsg = 0;
    int i;
    char **azResult;
    int ncols;
    int nrows;

    // Open the database
    rc = sqlite3_open("test.db", &db);
    if(rc != SQLITE_OK)
    {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the statement
    sql = "SELECT * FROM COMPANY;";
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if(rc != SQLITE_OK)
    {
        fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Step through the results
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        // Get the number of columns
        ncols = sqlite3_column_count(stmt);

        // Get the column names
        for(i = 0; i < ncols; i++)
        {
            printf("%s = ", sqlite3_column_name(stmt, i));
        }
        printf("\n");

        // Get the column values
        for(i = 0; i < ncols; i++)
        {
            printf("%s = ", sqlite3_column_text(stmt, i));
        }
        printf("\n");
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return 0;
}