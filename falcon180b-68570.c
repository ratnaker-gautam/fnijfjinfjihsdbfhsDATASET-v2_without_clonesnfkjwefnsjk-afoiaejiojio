//Falcon-180B DATASET v1.0 Category: Database querying ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function prototypes
void create_table(sqlite3* db);
int execute_query(sqlite3* db, const char* query);
void display_results(sqlite3_stmt* stmt);

int main() {
    sqlite3* db;
    char* errMsg = NULL;

    if (sqlite3_open("test.db", &db)) {
        printf("Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create table
    create_table(db);

    // Insert sample data
    char* sql = "INSERT INTO employees (name, position, salary) VALUES ('John Doe', 'Software Engineer', 75000);";
    execute_query(db, sql);

    sqlite3_close(db);
    return 0;
}

void create_table(sqlite3* db) {
    char* sql = "CREATE TABLE IF NOT EXISTS employees (" \
                "id INTEGER PRIMARY KEY AUTOINCREMENT," \
                "name TEXT NOT NULL," \
                "position TEXT NOT NULL," \
                "salary REAL NOT NULL);";

    char* errMsg = NULL;
    if (sqlite3_exec(db, sql, NULL, NULL, &errMsg)) {
        printf("SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

int execute_query(sqlite3* db, const char* query) {
    char* errMsg = NULL;
    int rc = sqlite3_exec(db, query, NULL, NULL, &errMsg);

    if (rc!= SQLITE_OK) {
        printf("SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        return rc;
    }

    return 0;
}

void display_results(sqlite3_stmt* stmt) {
    int numCols = sqlite3_column_count(stmt);
    printf("Name\tPosition\tSalary\n");

    while ((sqlite3_step(stmt)) == SQLITE_ROW) {
        for (int i = 0; i < numCols; i++) {
            printf("%s\t", sqlite3_column_text(stmt, i));
        }
        printf("\n");
    }
}