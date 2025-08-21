//Falcon-180B DATASET v1.0 Category: Database querying ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sqlite3.h>

// Callback function for the SQLite query results
static int callback(void *NotUsed, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to create a table in the database
void createTable(sqlite3 *db) {
    char *sql = "CREATE TABLE IF NOT EXISTS Users("
                "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                "Name TEXT NOT NULL,"
                "Email TEXT NOT NULL UNIQUE,"
                "Age INTEGER NOT NULL);";
    char *errMsg = 0;
    if (sqlite3_exec(db, sql, 0, 0, &errMsg)) {
        fprintf(stderr, "Error creating table: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Table created successfully.\n");
    }
}

// Function to insert data into the database
void insertData(sqlite3 *db) {
    char sql[100];
    sprintf(sql, "INSERT INTO Users(Name, Email, Age) VALUES('%s', '%s', %d);", "John Doe", "johndoe@example.com", 30);
    char *errMsg = 0;
    if (sqlite3_exec(db, sql, 0, 0, &errMsg)) {
        fprintf(stderr, "Error inserting data: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Data inserted successfully.\n");
    }
}

// Function to query data from the database
void queryData(sqlite3 *db) {
    char sql[100];
    sprintf(sql, "SELECT * FROM Users WHERE Age >= 25;");
    char *errMsg = 0;
    if (sqlite3_exec(db, sql, callback, 0, &errMsg)) {
        fprintf(stderr, "Error querying data: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

int main() {
    sqlite3 *db;
    int rc;

    // Create a new database
    rc = sqlite3_open("test.db", &db);

    // Create a table
    createTable(db);

    // Insert data
    insertData(db);

    // Query data
    queryData(db);

    // Close the database connection
    sqlite3_close(db);

    return 0;
}