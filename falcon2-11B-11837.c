//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sqlite3.h>

int main(int argc, char *argv[])
{
    sqlite3 *db;
    int rc;
    char *zErrMsg = 0;
    char *zSql = "SELECT * FROM customers";
    char *zTable;
    sqlite3_stmt *pStmt;

    // Open database
    if (sqlite3_open("example.db", &db)!= SQLITE_OK) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    // Create a table
    rc = sqlite3_exec(db, "CREATE TABLE customers(name text, age int, city text)", 0, 0, &zErrMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        exit(1);
    }

    // Insert some data
    rc = sqlite3_exec(db, "INSERT INTO customers VALUES('John Doe', 25, 'New York')", 0, 0, &zErrMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        exit(1);
    }

    // Query the database
    rc = sqlite3_prepare(db, zSql, -1, &pStmt, 0);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    rc = sqlite3_step(pStmt);
    if (rc!= SQLITE_ROW) {
        fprintf(stderr, "No rows in result set\n");
        sqlite3_finalize(pStmt);
        exit(1);
    }

    while (rc == SQLITE_ROW) {
        printf("%s, %d, %s\n", sqlite3_column_text(pStmt, 0), sqlite3_column_int(pStmt, 1), sqlite3_column_text(pStmt, 2));
        rc = sqlite3_step(pStmt);
    }

    sqlite3_finalize(pStmt);

    // Close database
    sqlite3_close(db);

    return 0;
}