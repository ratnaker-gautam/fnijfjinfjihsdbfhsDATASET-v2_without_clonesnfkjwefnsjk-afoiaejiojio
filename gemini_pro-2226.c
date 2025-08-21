//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// A custom data structure to store the result of a query
typedef struct {
    int id;
    char *name;
    int age;
} Person;

// A function to print the contents of a Person struct
void print_person(Person *person) {
    printf("ID: %d\n", person->id);
    printf("Name: %s\n", person->name);
    printf("Age: %d\n\n", person->age);
}

int main() {
    // Open a database connection
    sqlite3 *db;
    int rc = sqlite3_open("people.db", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Prepare a query statement
    sqlite3_stmt *stmt;
    const char *sql = "SELECT * FROM people WHERE age > ? AND name LIKE ?;";
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Bind parameters to the query statement
    int age = 20;
    const char *name = "%John%";
    rc = sqlite3_bind_int(stmt, 1, age);
    rc = sqlite3_bind_text(stmt, 2, name, -1, SQLITE_STATIC);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error binding parameters: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Execute the query and iterate through the results
    Person person;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        person.id = sqlite3_column_int(stmt, 0);
        person.name = (char *)sqlite3_column_text(stmt, 1);
        person.age = sqlite3_column_int(stmt, 2);

        // Print the contents of the Person struct
        print_person(&person);
    }

    // Finalize the query statement and close the database connection
    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}