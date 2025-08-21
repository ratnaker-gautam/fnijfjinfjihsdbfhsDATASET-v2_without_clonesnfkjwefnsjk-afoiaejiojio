//Falcon-180B DATASET v1.0 Category: Database querying ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function to execute SQL query and print results
void execute_query(sqlite3 *db, const char *sql) {
    char *zErrMsg = 0;
    int rc;
    sqlite3_stmt *stmt;

    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return;
    }

    while ((rc = sqlite3_step(stmt))!= SQLITE_DONE) {
        if (rc!= SQLITE_ROW) {
            fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
            sqlite3_finalize(stmt);
            return;
        }

        for (int i = 0; i < sqlite3_column_count(stmt); i++) {
            printf("%s = %s\n", sqlite3_column_name(stmt, i), sqlite3_column_text(stmt, i));
        }
    }

    sqlite3_finalize(stmt);
}

// Function to create table and insert sample data
void create_table_and_insert_data(sqlite3 *db) {
    const char *sql =
        "CREATE TABLE IF NOT EXISTS users("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT,"
        "email TEXT,"
        "age INTEGER);";

    char *errMsg = 0;
    int rc;

    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Table created successfully\n");
    }

    const char *sample_data_sql =
        "INSERT INTO users(name, email, age) VALUES('John Doe', 'johndoe@example.com', 30);"
        "INSERT INTO users(name, email, age) VALUES('Jane Smith', 'janesmith@example.com', 28);";

    rc = sqlite3_exec(db, sample_data_sql, 0, 0, &errMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Sample data inserted successfully\n");
    }
}

int main() {
    sqlite3 *db;
    int rc;

    rc = sqlite3_open("test.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    create_table_and_insert_data(db);

    // Query to retrieve all records from users table
    const char *sql = "SELECT * FROM users;";
    execute_query(db, sql);

    // Query to retrieve records based on age
    const char *age_query_sql = "SELECT * FROM users WHERE age > 25;";
    execute_query(db, age_query_sql);

    // Query to retrieve records based on email
    const char *email_query_sql = "SELECT * FROM users WHERE email = 'johndoe@example.com';";
    execute_query(db, email_query_sql);

    sqlite3_close(db);

    return 0;
}