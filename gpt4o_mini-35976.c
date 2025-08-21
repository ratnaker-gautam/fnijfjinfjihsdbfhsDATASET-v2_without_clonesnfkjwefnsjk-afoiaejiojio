//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define DB_NAME "example.db"

// Function to handle errors and print messages
void handleError(int rc, sqlite3* db) {
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }
}

// Function to connect to the database
sqlite3* connectDatabase(const char* dbName) {
    sqlite3* db;
    int rc = sqlite3_open(dbName, &db);
    handleError(rc, db);
    return db;
}

// Function to create a table
void createTable(sqlite3* db) {
    const char* sqlCreateTable = "CREATE TABLE IF NOT EXISTS records ("
                                  "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                                  "name TEXT NOT NULL, "
                                  "age INT NOT NULL);";

    char* errMsg = 0;
    int rc = sqlite3_exec(db, sqlCreateTable, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

// Function to insert a record
void insertRecord(sqlite3* db, const char* name, int age) {
    sqlite3_stmt* stmt;
    const char* sqlInsert = "INSERT INTO records (name, age) VALUES (?, ?);";
    int rc = sqlite3_prepare_v2(db, sqlInsert, -1, &stmt, 0);
    handleError(rc, db);

    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, age);

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(db));
    }
    sqlite3_finalize(stmt);
}

// Function to query records
void queryRecords(sqlite3* db) {
    const char* sqlQuery = "SELECT id, name, age FROM records;";
    sqlite3_stmt* stmt;

    int rc = sqlite3_prepare_v2(db, sqlQuery, -1, &stmt, 0);
    handleError(rc, db);

    printf("Records:\n");
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char* name = (const char*)sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        printf("ID: %d, Name: %s, Age: %d\n", id, name, age);
    }

    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Execution finished with error: %s\n", sqlite3_errmsg(db));
    }
    sqlite3_finalize(stmt);
}

// Function to close the database
void closeDatabase(sqlite3* db) {
    sqlite3_close(db);
}

int main(void) {
    sqlite3* db = connectDatabase(DB_NAME);
    createTable(db);

    // Inserting sample records
    insertRecord(db, "Alice", 30);
    insertRecord(db, "Bob", 25);
    insertRecord(db, "Charlie", 35);

    // Querying and displaying records
    queryRecords(db);

    // Closing the database connection
    closeDatabase(db);
    return 0;
}