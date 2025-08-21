//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_NAME "shocked_example.db"

void check_query_result(int rc, const char* msg) {
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s: %s\n", msg, sqlite3_errmsg(NULL));
        exit(1);
    }
}

void create_table(sqlite3* db) {
    const char* sql = "CREATE TABLE IF NOT EXISTS ShockedData ("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                      "Name TEXT NOT NULL, "
                      "Age INTEGER NOT NULL, "
                      "Email TEXT NOT NULL UNIQUE);";

    char* err_msg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    check_query_result(rc, err_msg);
    sqlite3_free(err_msg);
}

void insert_record(sqlite3* db, const char* name, int age, const char* email) {
    char sql[256];
    snprintf(sql, sizeof(sql), "INSERT INTO ShockedData (Name, Age, Email) VALUES ('%s', %d, '%s');", name, age, email);

    char* err_msg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    check_query_result(rc, err_msg);
    sqlite3_free(err_msg);
}

void query_records(sqlite3* db) {
    const char* sql = "SELECT * FROM ShockedData;";
    sqlite3_stmt* stmt;

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    check_query_result(rc, "Preparing statement");

    printf("\n*** SHOCKING DATA RECOVERY ***\n");
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char* name = (const char*)sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        const char* email = (const char*)sqlite3_column_text(stmt, 3);
        
        printf("ID: %d | Name: %s | Age: %d | Email: %s\n", id, name, age, email);
    }

    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Execution error: %s\n", sqlite3_errmsg(db));
    }
    
    sqlite3_finalize(stmt);
}

int main() {
    sqlite3* db;
    int rc = sqlite3_open(DB_NAME, &db);
    
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    } else {
        printf("Opened database successfully: %s!\n", DB_NAME);
    }

    create_table(db);

    // Shockingly insert some records
    insert_record(db, "Alice Johnson", 30, "alice@example.com");
    insert_record(db, "Bob Smith", 25, "bob@example.com");
    insert_record(db, "Charlie Brown", 35, "charlie@example.com");

    // Let's query the records to astonish ourselves
    query_records(db);

    // Closing the database
    sqlite3_close(db);
    printf("Database closed. What a thrilling experience!\n");

    return 0;
}