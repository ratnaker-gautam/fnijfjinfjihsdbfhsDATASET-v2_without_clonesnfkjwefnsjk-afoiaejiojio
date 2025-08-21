//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Function to create a database connection
int create_db_connection(char *db_file, sqlite3 **db) {
    sqlite3 *db_conn;
    int rc;

    rc = sqlite3_open(db_file, &db_conn);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db_conn));
        return rc;
    }

    *db = db_conn;
    return 0;
}

// Function to execute SQL queries
int execute_sql(sqlite3 *db, const char *sql, int (*callback)(void *data, int num_rows, char **row), void *data) {
    int rc;
    char *zErrMsg = 0;

    rc = sqlite3_exec(db, sql, callback, data, &zErrMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        return rc;
    }

    return 0;
}

// Function to read data from the database using SELECT query
int read_data(sqlite3 *db, const char *sql, int (*callback)(void *data, int num_rows, char **row), void *data) {
    int rc;
    char *zErrMsg = 0;

    rc = sqlite3_exec(db, sql, callback, data, &zErrMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        return rc;
    }

    return 0;
}

// Function to write data to the database using INSERT query
int insert_data(sqlite3 *db, const char *sql, int (*callback)(void *data, int num_rows, char **row), void *data) {
    int rc;
    char *zErrMsg = 0;

    rc = sqlite3_exec(db, sql, callback, data, &zErrMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        return rc;
    }

    return 0;
}

// Function to update data in the database using UPDATE query
int update_data(sqlite3 *db, const char *sql, int (*callback)(void *data, int num_rows, char **row), void *data) {
    int rc;
    char *zErrMsg = 0;

    rc = sqlite3_exec(db, sql, callback, data, &zErrMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        return rc;
    }

    return 0;
}

// Function to delete data from the database using DELETE query
int delete_data(sqlite3 *db, const char *sql, int (*callback)(void *data, int num_rows, char **row), void *data) {
    int rc;
    char *zErrMsg = 0;

    rc = sqlite3_exec(db, sql, callback, data, &zErrMsg);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        return rc;
    }

    return 0;
}

// Main function to demonstrate database operations
int main() {
    sqlite3 *db;
    const char *db_file = "mydb.db";
    const char *create_table_sql = "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)";
    const char *insert_data_sql = "INSERT INTO users VALUES (?,?,?)";
    const char *select_data_sql = "SELECT * FROM users";
    const char *update_data_sql = "UPDATE users SET age =? WHERE id =?";
    const char *delete_data_sql = "DELETE FROM users WHERE id =?";
    int rc;

    // Create a database connection
    rc = create_db_connection(db_file, &db);
    if (rc) {
        fprintf(stderr, "Can't create database: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    // Create a table if it doesn't exist
    rc = execute_sql(db, create_table_sql, NULL, NULL);
    if (rc) {
        fprintf(stderr, "Can't create table: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    // Insert some data into the table
    rc = insert_data(db, insert_data_sql, NULL, NULL);
    if (rc) {
        fprintf(stderr, "Can't insert data: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    // Read all the data from the table
    rc = read_data(db, select_data_sql, NULL, NULL);
    if (rc) {
        fprintf(stderr, "Can't read data: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    // Update the age of one record
    rc = update_data(db, update_data_sql, NULL, NULL);
    if (rc) {
        fprintf(stderr, "Can't update data: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    // Delete one record from the table
    rc = delete_data(db, delete_data_sql, NULL, NULL);
    if (rc) {
        fprintf(stderr, "Can't delete data: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    // Close the database connection
    rc = sqlite3_close(db);
    if (rc) {
        fprintf(stderr, "Can't close database: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    return 0;
}