//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Callback function to process query results
static int callback(void *data, int argc, char **argv, char **azColName) {
    printf("%s:\n", (const char *)data);
    for(int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

int main() {
    sqlite3 *db;
    char *errMsg = 0;
    int rc;

    // Exciting: Open the database
    rc = sqlite3_open("exciting.db", &db);
    
    // Check if the database opened successfully!
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return(0);
    } else {
        fprintf(stdout, "Opened database successfully!\n");
    }

    // Create an exciting table if it doesn't exist
    const char *createTableSQL = 
        "CREATE TABLE IF NOT EXISTS EXCITEMENT("  \
        "ID INT PRIMARY KEY NOT NULL," \
        "DESCRIPTION TEXT NOT NULL);";
    
    // Execute the SQL statement
    rc = sqlite3_exec(db, createTableSQL, 0, 0, &errMsg);
    
    // Check if the table creation was successful
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Table created or already exists!\n");
    }

    // Exciting data to insert!
    const char *insertSQL = 
        "INSERT INTO EXCITEMENT (ID, DESCRIPTION) VALUES " \
        "(1, 'The thrill of programming!'), " \
        "(2, 'Discovering new languages!'), " \
        "(3, 'Finding bugs and fixing them!');";

    rc = sqlite3_exec(db, insertSQL, 0, 0, &errMsg);
    
    // Check if the inserts were successful
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error during insert: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Records inserted successfully!\n");
    }

    // Prepare to query the data
    const char *selectSQL = "SELECT * FROM EXCITEMENT;";
    fprintf(stdout, "Querying data...\n");

    // Execute the SELECT statement
    rc = sqlite3_exec(db, selectSQL, callback, (void*)"Exciting Records", &errMsg);
    
    // Check if the select was successful
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error during select: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Data queried successfully!\n");
    }

    // Close the database connection
    sqlite3_close(db);
    fprintf(stdout, "Database connection closed successfully!\n");

    return 0;
}