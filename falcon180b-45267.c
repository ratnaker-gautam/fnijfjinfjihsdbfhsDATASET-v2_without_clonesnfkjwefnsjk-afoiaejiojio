//Falcon-180B DATASET v1.0 Category: Database querying ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Function to execute SQL query
int execute_query(sqlite3 *db, char *sql) {
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_exec(db, sql, NULL, 0, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        return 1;
    } else {
        return 0;
    }
}

// Function to display query results
void display_results(sqlite3_stmt *stmt) {
    int i;
    int num_cols = sqlite3_column_count(stmt);

    for (i = 0; i < num_cols; i++) {
        printf("%s ", sqlite3_column_name(stmt, i));
    }

    printf("\n");

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int j;

        for (j = 0; j < num_cols; j++) {
            printf("%s ", sqlite3_column_text(stmt, j));
        }

        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    sqlite3 *db;
    int rc;

    // Open database
    rc = sqlite3_open("example.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create table
    char *sql1 = "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER);";
    execute_query(db, sql1);

    // Insert data
    char *sql2 = "INSERT INTO users (name, age) VALUES ('John', 25);";
    execute_query(db, sql2);

    // Update data
    char *sql3 = "UPDATE users SET age = 26 WHERE id = 1;";
    execute_query(db, sql3);

    // Select data
    char *sql4 = "SELECT * FROM users;";
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, sql4, -1, &stmt, NULL);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    display_results(stmt);

    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}