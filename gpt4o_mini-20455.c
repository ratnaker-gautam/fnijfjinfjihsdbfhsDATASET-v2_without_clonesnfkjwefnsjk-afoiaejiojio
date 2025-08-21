//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_QUERY_LENGTH 256

// Function to execute the SQL query
int execute_query(sqlite3 *db, const char *sql) {
    char *err_msg = 0;
    
    // Execute SQL statement
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    
    if (rc != SQLITE_OK ) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        return rc;
    } else {
        printf("Query executed successfully.\n");
        return SQLITE_OK;
    }
}

// Callback function to display retrieved data
static int callback(void *data, int argc, char **argv, char **azColName) {
    int i;
    printf("%s: ", (const char*)data);
    for (i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to fetch data from the database
void fetch_data(sqlite3 *db, const char *sql) {
    char *err_msg = 0;

    // Execute SQL statement and display results
    int rc = sqlite3_exec(db, sql, callback, (void*)"Callback Function", &err_msg);
    
    if (rc != SQLITE_OK ) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

// Initialize database and create table
void initialize_database(sqlite3 **db) {
    int rc = sqlite3_open("test.db", db);
    
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(*db));
        return;
    } else {
        fprintf(stdout, "Opened database successfully\n");
    }

    const char *sql = 
        "CREATE TABLE IF NOT EXISTS Students("
        "Id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "Name TEXT NOT NULL,"
        "Age INT NOT NULL);";
    
    execute_query(*db, sql);
}

// Function to insert sample data
void insert_sample_data(sqlite3 *db) {
    char sql[MAX_QUERY_LENGTH];

    // Sample data for students
    const char *names[] = {"Alice", "Bob", "Charlie", "David", "Eve"};
    int ages[] = {20, 21, 22, 23, 24};
    
    for (int i = 0; i < 5; i++) {
        snprintf(sql, sizeof(sql), "INSERT INTO Students (Name, Age) VALUES ('%s', %d);", names[i], ages[i]);
        execute_query(db, sql);
    }
}

// Function to query all students
void query_all_students(sqlite3 *db) {
    const char *sql = "SELECT * FROM Students;";
    fetch_data(db, sql);
}

// Clean up and close the database
void close_database(sqlite3 *db) {
    sqlite3_close(db);
    printf("Database closed successfully.\n");
}

int main() {
    sqlite3 *db;

    // Initialize database and create table
    initialize_database(&db);

    // Insert sample data into the Students table
    insert_sample_data(db);

    // Query and display all student records
    query_all_students(db);

    // Close database connection
    close_database(db);

    return 0;
}