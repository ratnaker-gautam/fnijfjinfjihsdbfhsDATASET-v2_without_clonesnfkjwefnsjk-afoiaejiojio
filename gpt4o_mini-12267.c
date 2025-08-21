//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Callback function to display the results
static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

int main() {
    sqlite3 *db;
    char *errMsg = 0;
    int rc;

    // Open or create a database
    rc = sqlite3_open("example.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return(0);
    } else {
        fprintf(stderr, "Opened database successfully\n");
    }

    // Create a SQL table
    const char *sqlCreateTable = "CREATE TABLE IF NOT EXISTS PERSON("
                                  "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                                  "NAME TEXT NOT NULL,"
                                  "AGE INT NOT NULL);";
    
    rc = sqlite3_exec(db, sqlCreateTable, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Table created successfully\n");
    }

    // Insert data into the table
    const char *sqlInsert = "INSERT INTO PERSON (NAME, AGE) VALUES ('Alice', 30);"
                            "INSERT INTO PERSON (NAME, AGE) VALUES ('Bob', 25);"
                            "INSERT INTO PERSON (NAME, AGE) VALUES ('Charlie', 35);";

    rc = sqlite3_exec(db, sqlInsert, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Data inserted successfully\n");
    }

    // Query the database
    const char *sqlSelect = "SELECT * FROM PERSON;";
    rc = sqlite3_exec(db, sqlSelect, callback, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Data retrieved successfully\n");
    }

    // Close the database connection
    sqlite3_close(db);
    return 0;
}