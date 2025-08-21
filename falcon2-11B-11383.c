//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: systematic
#include <stdio.h>
#include <sqlite3.h>
#include <string.h>

int main(int argc, char *argv[]) {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;
    char *sql = "SELECT * FROM myTable";
    sqlite3_stmt *stmt;

    // Open the database
    rc = sqlite3_open("mydatabase.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    // Create a statement
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, &zErrMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "Can't prepare statement: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    // Execute the statement
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
        // Print the result
        printf("Row %d\n", rc);
        rc = sqlite3_column_int(stmt, 0);
        printf("Column 0: %d\n", rc);
        rc = sqlite3_column_int(stmt, 1);
        printf("Column 1: %d\n", rc);
        rc = sqlite3_column_int(stmt, 2);
        printf("Column 2: %d\n", rc);
        rc = sqlite3_column_int(stmt, 3);
        printf("Column 3: %d\n", rc);
        rc = sqlite3_column_int(stmt, 4);
        printf("Column 4: %d\n", rc);
        rc = sqlite3_column_int(stmt, 5);
        printf("Column 5: %d\n", rc);
        rc = sqlite3_column_int(stmt, 6);
        printf("Column 6: %d\n", rc);
        rc = sqlite3_column_int(stmt, 7);
        printf("Column 7: %d\n", rc);
    } else {
        printf("No rows found.\n");
    }

    // Cleanup
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 0;
}