//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
    // Open the database
    sqlite3 *db;
    int rc = sqlite3_open("mydb.db", &db);
    if(rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the SQL statement
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, "SELECT * FROM people WHERE name LIKE ?;", -1, &stmt, NULL);
    if(rc) {
        fprintf(stderr, "Can't prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Bind the parameter
    rc = sqlite3_bind_text(stmt, 1, "%John%", -1, SQLITE_STATIC);
    if(rc) {
        fprintf(stderr, "Can't bind parameter: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Execute the statement
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Get the column values
        int id = sqlite3_column_int(stmt, 0);
        const char *name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);

        // Print the results
        printf("%d %s %d\n", id, name, age);
    }

    if(rc != SQLITE_DONE) {
        fprintf(stderr, "Can't execute statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return 0;
}