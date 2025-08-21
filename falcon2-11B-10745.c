//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main()
{
    // Connect to the database
    sqlite3* db;
    int rc = sqlite3_open("example.db", &db);
    if (rc!= SQLITE_OK)
    {
        printf("Error opening database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    // Create a table
    sqlite3_stmt* stmt;
    rc = sqlite3_prepare_v2(db, "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)", -1, &stmt, NULL);
    if (rc!= SQLITE_OK)
    {
        printf("Error creating table: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        exit(1);
    }
    rc = sqlite3_step(stmt);
    if (rc!= SQLITE_DONE)
    {
        printf("Error creating table: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        exit(1);
    }

    // Insert data into the table
    sqlite3_stmt* stmt2;
    rc = sqlite3_prepare_v2(db, "INSERT INTO users (name, age) VALUES (?,?)", -1, &stmt2, NULL);
    if (rc!= SQLITE_OK)
    {
        printf("Error preparing insert statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt2);
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        exit(1);
    }

    int numCols = sqlite3_column_count(stmt2);
    while (numCols > 0)
    {
        int id = sqlite3_column_int(stmt2, 0);
        char* name = sqlite3_column_text(stmt2, 1);
        int age = sqlite3_column_int(stmt2, 2);
        printf("%d %s %d\n", id, name, age);
        numCols--;
    }

    sqlite3_finalize(stmt2);

    // Query the database
    sqlite3_stmt* stmt3;
    rc = sqlite3_prepare_v2(db, "SELECT * FROM users", -1, &stmt3, NULL);
    if (rc!= SQLITE_OK)
    {
        printf("Error preparing query statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt3);
        sqlite3_close(db);
        exit(1);
    }

    while (1)
    {
        rc = sqlite3_step(stmt3);
        if (rc == SQLITE_ROW)
        {
            printf("ID: %d, Name: %s, Age: %d\n", sqlite3_column_int(stmt3, 0), sqlite3_column_text(stmt3, 1), sqlite3_column_int(stmt3, 2));
        }
        else if (rc == SQLITE_DONE)
        {
            break;
        }
        else
        {
            printf("Error executing query: %s\n", sqlite3_errmsg(db));
            sqlite3_finalize(stmt3);
            sqlite3_close(db);
            exit(1);
        }
    }

    sqlite3_finalize(stmt3);

    // Display the results
    printf("Results:\n");
    sqlite3_stmt* stmt4;
    rc = sqlite3_prepare_v2(db, "SELECT * FROM users", -1, &stmt4, NULL);
    if (rc!= SQLITE_OK)
    {
        printf("Error preparing select statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt4);
        sqlite3_close(db);
        exit(1);
    }

    while (1)
    {
        rc = sqlite3_step(stmt4);
        if (rc == SQLITE_ROW)
        {
            printf("ID: %d, Name: %s, Age: %d\n", sqlite3_column_int(stmt4, 0), sqlite3_column_text(stmt4, 1), sqlite3_column_int(stmt4, 2));
        }
        else if (rc == SQLITE_DONE)
        {
            break;
        }
        else
        {
            printf("Error executing query: %s\n", sqlite3_errmsg(db));
            sqlite3_finalize(stmt4);
            sqlite3_close(db);
            exit(1);
        }
    }

    sqlite3_finalize(stmt4);

    // Close the database
    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}