//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function to handle SQLite errors
void handle_sqlite_error(int rc, char *zErrMsg) {
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQLite error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }
}

// Function to query and print statistics
void query_statistics(sqlite3 *db) {
    const char *sql = "SELECT category, AVG(value) as avg_value, MAX(value) as max_value, MIN(value) as min_value FROM data GROUP BY category;";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);

    handle_sqlite_error(rc, sqlite3_errmsg(db));

    printf("Category Statistics:\n");
    printf("%-20s %-10s %-10s %-10s\n", "Category", "Avg", "Max", "Min");

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *category = (const char *)sqlite3_column_text(stmt, 0);
        double avg_value = sqlite3_column_double(stmt, 1);
        double max_value = sqlite3_column_double(stmt, 2);
        double min_value = sqlite3_column_double(stmt, 3);

        printf("%-20s %-10.2f %-10.2f %-10.2f\n", category, avg_value, max_value, min_value);
    }

    sqlite3_finalize(stmt);
}

// Sample data initialization function
void initialize_data(sqlite3 *db) {
    char *errMsg = 0;
    const char *sql = 
        "CREATE TABLE IF NOT EXISTS data ("
        "id INTEGER PRIMARY KEY, "
        "category TEXT, "
        "value REAL); "
        "INSERT INTO data (category, value) VALUES "
        "('Category A', 23.5), ('Category A', 31.2), ('Category B', 12.6), "
        "('Category B', 45.7), ('Category A', 17.3), ('Category C', 32.5), "
        "('Category C', 10.0), ('Category C', 25.3);";

    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    handle_sqlite_error(rc, errMsg);
}

// Main function
int main() {
    sqlite3 *db;
    int rc = sqlite3_open("statistics.db", &db);

    handle_sqlite_error(rc, sqlite3_errmsg(db));

    initialize_data(db);
    
    query_statistics(db);

    sqlite3_close(db);
    return 0;
}