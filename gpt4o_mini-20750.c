//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Callback function to display results from the SQLite query
static int callback(void *data, int argc, char **argv, char **azColName) {
    for(int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to execute a query without returning any result
void execute_query(sqlite3 *db, const char *sql) {
    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

// Function to insert a record using a prepared statement
void insert_record(sqlite3 *db, const char *name, int age) {
    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO People (Name, Age) VALUES (?, ?)";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement. SQL error: %s\n", sqlite3_errmsg(db));
        return;
    }

    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, age);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(db));
    }
    sqlite3_finalize(stmt);
}

// Function to fetch and display all records from the People table
void fetch_records(sqlite3 *db) {
    const char *sql = "SELECT * FROM People";
    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql, callback, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

int main(int argc, char *argv[]) {
    sqlite3 *db;
    int exit = sqlite3_open("test.db", &db);

    if (exit) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        return exit;
    }
    fprintf(stderr, "Opened database successfully\n");

    // Create People table if not exists
    const char *create_table_sql = "CREATE TABLE IF NOT EXISTS People ("
                                    "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                                    "Name TEXT NOT NULL, "
                                    "Age INTEGER NOT NULL);";
    execute_query(db, create_table_sql);

    // Insert some records
    insert_record(db, "Alice", 30);
    insert_record(db, "Bob", 25);
    insert_record(db, "Charlie", 35);

    // Fetch and print all records
    printf("Records in the People table:\n");
    fetch_records(db);

    // Clean up and close the database
    sqlite3_close(db);
    return 0;
}