//Falcon-180B DATASET v1.0 Category: Database querying ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function to create table in the database
void createTable(sqlite3* db) {
    char* sql = "CREATE TABLE IF NOT EXISTS Users("
                    "ID INTEGER PRIMARY KEY,"
                    "Name TEXT NOT NULL,"
                    "Email TEXT NOT NULL,"
                    "Age INTEGER);";
    char* errMsg = NULL;

    if(sqlite3_exec(db, sql, NULL, NULL, &errMsg)) {
        fprintf(stderr, "Error creating table: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Table created successfully\n");
    }
}

// Function to insert data into the database
void insertData(sqlite3* db) {
    char* sql = "INSERT INTO Users(Name, Email, Age) VALUES('John', 'john@example.com', 30);";
    char* errMsg = NULL;

    if(sqlite3_exec(db, sql, NULL, NULL, &errMsg)) {
        fprintf(stderr, "Error inserting data: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Data inserted successfully\n");
    }
}

// Function to query data from the database
void queryData(sqlite3* db) {
    char* sql = "SELECT * FROM Users WHERE Age > 25;";
    char* errMsg = NULL;
    sqlite3_stmt* stmt;

    if(sqlite3_prepare_v2(db, sql, -1, &stmt, NULL)!= SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return;
    }

    while((sqlite3_step(stmt) == SQLITE_ROW)) {
        int id = sqlite3_column_int(stmt, 0);
        const char* name = (const char*)sqlite3_column_text(stmt, 1);
        const char* email = (const char*)sqlite3_column_text(stmt, 2);
        int age = sqlite3_column_int(stmt, 3);

        printf("ID: %d\nName: %s\nEmail: %s\nAge: %d\n\n", id, name, email, age);
    }

    if(sqlite3_finalize(stmt)!= SQLITE_OK) {
        fprintf(stderr, "Error finalizing statement: %s\n", sqlite3_errmsg(db));
    }
}

int main(int argc, char** argv) {
    sqlite3* db;

    if(sqlite3_open("test.db", &db)) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    createTable(db);
    insertData(db);
    queryData(db);

    sqlite3_close(db);

    return 0;
}