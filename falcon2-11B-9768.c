//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Connect to the database
int main() {
    sqlite3 *db;
    char *errMsg = 0;
    int rc;
    rc = sqlite3_open("database.db", &db);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
    
    // Create a cursor to execute queries
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, "SELECT * FROM customers WHERE age >? AND name LIKE?", -1, &stmt, 0);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "Can't prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
    
    // Set the parameters for the query
    int age = 30;
    const char *name = "John%";
    rc = sqlite3_bind_int(stmt, 1, age);
    rc = sqlite3_bind_text(stmt, 2, name, -1, SQLITE_STATIC);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "Can't bind parameter: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        exit(1);
    }
    
    // Execute the query
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_DONE) {
        fprintf(stderr, "No results found.\n");
    } else if (rc == SQLITE_ROW) {
        printf("Name: %s\n", sqlite3_column_text(stmt, 0));
        printf("Age: %d\n", sqlite3_column_int(stmt, 1));
        printf("Address: %s\n", sqlite3_column_text(stmt, 2));
    }
    
    // Finalize the statement
    rc = sqlite3_finalize(stmt);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "Can't finalize statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
    
    // Close the database
    rc = sqlite3_close(db);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "Can't close database: %s\n", sqlite3_errmsg(db));
        exit(1);
    }
    
    // Exit the program
    return 0;
}