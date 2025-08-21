//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Callback function to display results of the query
static int callback(void *data, int argc, char **argv, char **azColName) {
    fprintf(stderr, "%s: ", (const char*)data);
    for (int i = 0; i < argc; i++) {
        printf("%s = ", azColName[i]);
        printf("%s ", argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

void createTable(sqlite3 *db) {
    char *errMsg;
    const char *sql = "CREATE TABLE IF NOT EXISTS Users("  \
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT," \
                      "Name TEXT NOT NULL," \
                      "Age INTEGER NOT NULL);";

    if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Table created successfully\n");
    }
}

void insertData(sqlite3 *db, const char *name, int age) {
    char *errMsg;
    char sql[256];

    snprintf(sql, sizeof(sql), "INSERT INTO Users (Name, Age) VALUES('%s', %d);", name, age);

    if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Record inserted successfully\n");
    }
}

void queryData(sqlite3 *db) {
    char *errMsg;
    const char *data = "Callback function called";
    const char *sql = "SELECT * FROM Users;";

    if (sqlite3_exec(db, sql, callback, (void*)data, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

int main() {
    sqlite3 *db;
    
    // Open the database
    int rc = sqlite3_open("test.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return(0);
    } else {
        fprintf(stdout, "Opened database successfully\n");
    }

    // Create table
    createTable(db);

    // Insert data
    insertData(db, "Alice", 30);
    insertData(db, "Bob", 25);
    insertData(db, "Charlie", 35);

    // Query data
    queryData(db);

    // Close the database
    sqlite3_close(db);
    
    return 0;
}