//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define DB_NAME "students.db"

// Function to execute SQL statements
int execute_sql(sqlite3 *db, const char *sql) {
    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
    
    return rc;
}

// Callback function to display query results
int query_callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s: %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to insert a new student record
void insert_student(sqlite3 *db, const char *name, int age) {
    char sql[256];
    snprintf(sql, sizeof(sql), "INSERT INTO STUDENTS (NAME, AGE) VALUES ('%s', %d);", name, age);
    
    execute_sql(db, sql);
}

// Function to create the students table
void create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS STUDENTS (" \
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT," \
                      "NAME TEXT NOT NULL," \
                      "AGE INTEGER NOT NULL);";
                      
    execute_sql(db, sql);
}

// Function to query and display all students
void query_students(sqlite3 *db) {
    const char *sql = "SELECT * FROM STUDENTS;";
    
    printf("Querying all students:\n");
    execute_sql(db, sql);
    
    sqlite3_exec(db, sql, query_callback, 0, 0);
}

// Function to delete all students
void delete_all_students(sqlite3 *db) {
    const char *sql = "DELETE FROM STUDENTS;";
    execute_sql(db, sql);
}

// Main function
int main() {
    sqlite3 *db;
    int rc;

    // Open the database
    rc = sqlite3_open(DB_NAME, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    } else {
        fprintf(stderr, "Opened database successfully\n");
    }

    // Create the students table
    create_table(db);

    // Insert some student records
    insert_student(db, "Alice Johnson", 20);
    insert_student(db, "Bob Smith", 22);
    insert_student(db, "Charlie Brown", 21);

    // Query and display the students
    query_students(db);

    // Clean up: delete all records
    delete_all_students(db);
    printf("All students deleted.\n");

    // Close the database
    sqlite3_close(db);
    return EXIT_SUCCESS;
}