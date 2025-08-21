//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// A colorful macro to print the results of a query
#define PRINT_RESULTS(stmt)                                                  \
    {                                                                         \
        int res = sqlite3_step(stmt);                                        \
        if (res == SQLITE_ROW) {                                             \
            printf("Hooray! We found a row!\n");                            \
            printf("ID: %d\n", sqlite3_column_int(stmt, 0));                \
            printf("Name: %s\n", sqlite3_column_text(stmt, 1));             \
            printf("Age: %d\n", sqlite3_column_int(stmt, 2));                \
        } else if (res == SQLITE_DONE) {                                     \
            printf("Oops! No more rows to fetch.\n");                        \
        } else {                                                              \
            printf("Oh no! Something went wrong: %s\n",                      \
                   sqlite3_errmsg(db));                                     \
        }                                                                     \
    }

int main() {
    // Let's start by opening a database connection
    sqlite3 *db;
    int rc = sqlite3_open("database.sqlite", &db);

    if (rc != SQLITE_OK) {
        printf("Oops! Couldn't open the database: %s\n", sqlite3_errmsg(db));
        return -1;
    }

    // Now, let's prepare a query to fetch some data
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, "SELECT * FROM people WHERE age > 20", -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        printf("Oh no! Couldn't prepare the query: %s\n", sqlite3_errmsg(db));
        return -1;
    }

    // Time to execute the query and see what we get
    while (1) {
        PRINT_RESULTS(stmt);
        if (sqlite3_step(stmt) != SQLITE_ROW) {
            break;
        }
    }

    // We're done with the query, so let's clean up
    sqlite3_finalize(stmt);

    // And finally, let's close the database connection
    sqlite3_close(db);

    return 0;
}