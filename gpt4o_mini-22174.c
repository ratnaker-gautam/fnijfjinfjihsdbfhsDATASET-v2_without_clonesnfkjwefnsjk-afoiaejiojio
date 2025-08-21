//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Structure to represent a person
typedef struct {
    int id;
    char name[50];
    int age;
} Person;

// Function to print the retrieved person from the database
void print_person(Person *p) {
    printf("ID: %d, Name: %s, Age: %d\n", p->id, p->name, p->age);
}

// Callback function for sqlite3_exec
static int callback(void *data, int argc, char **argv, char **azColName) {
    Person person;
    person.id = atoi(argv[0]);
    strcpy(person.name, argv[1]);
    person.age = atoi(argv[2]);
    print_person(&person);
    return 0;
}

// Function to execute a query
void execute_query(sqlite3 *db, const char *query) {
    char *err_msg = 0;
    if (sqlite3_exec(db, query, callback, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

// Function to create the Table and insert sample data
void create_table_and_insert_data(sqlite3 *db) {
    char *err_msg = 0;
    
    // Create table
    const char *sql_create_table =
        "CREATE TABLE IF NOT EXISTS Person("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "NAME TEXT NOT NULL,"
        "AGE INT NOT NULL);";
    
    if (sqlite3_exec(db, sql_create_table, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }

    // Insert sample data
    const char *sql_insert_data =
        "INSERT INTO Person (NAME, AGE) VALUES "
        "('Alice', 30),"
        "('Bob', 25),"
        "('Charlie', 35);";

    if (sqlite3_exec(db, sql_insert_data, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

// Main function
int main() {
    sqlite3 *db;

    // Open database
    if (sqlite3_open("person.db", &db)) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return -1;
    }

    // Create table and insert sample data
    create_table_and_insert_data(db);

    // Query to select all persons
    const char *sql_select_all = "SELECT * FROM Person;";
    
    // Execute the query to select all persons
    printf("All persons in the database:\n");
    execute_query(db, sql_select_all);

    // Query to select persons above a certain age
    int age_limit = 30;
    char sql_select_age[100];
    snprintf(sql_select_age, sizeof(sql_select_age),
             "SELECT * FROM Person WHERE AGE > %d;", age_limit);
    
    // Execute the query to select persons above age limit
    printf("Persons above %d years old:\n", age_limit);
    execute_query(db, sql_select_age);

    // Clean up and close the database
    sqlite3_close(db);
    return 0;
}