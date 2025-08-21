//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sqlite3.h>

int main(int argc, char *argv[]) {
    // Open the database
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;
    if (sqlite3_open("test.db", &db) == SQLITE_OK) {
        printf("Opened database successfully\n");
    } else {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    // Create a table
    char *sql = "CREATE TABLE IF NOT EXISTS students (name text, age int, grade text)";
    if (sqlite3_exec(db, sql, 0, 0, &zErrMsg)!= SQLITE_OK) {
        fprintf(stderr, "Can't create table: %s\n", zErrMsg);
        sqlite3_close(db);
        exit(1);
    } else {
        printf("Table created successfully\n");
    }

    // Insert some data into the table
    sql = "INSERT INTO students VALUES ('John', 20, 'A')";
    if (sqlite3_exec(db, sql, 0, 0, &zErrMsg)!= SQLITE_OK) {
        fprintf(stderr, "Can't insert data: %s\n", zErrMsg);
        sqlite3_close(db);
        exit(1);
    } else {
        printf("Data inserted successfully\n");
    }

    // Query the table and print the results
    sql = "SELECT * FROM students WHERE grade = 'A'";
    if (sqlite3_exec(db, sql, 0, 0, &zErrMsg)!= SQLITE_OK) {
        fprintf(stderr, "Can't query data: %s\n", zErrMsg);
        sqlite3_close(db);
        exit(1);
    } else {
        printf("Query executed successfully\n");
    }

    // Close the database
    sqlite3_close(db);

    return 0;
}