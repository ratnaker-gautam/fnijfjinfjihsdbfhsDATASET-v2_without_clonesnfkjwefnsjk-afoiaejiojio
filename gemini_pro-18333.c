//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// A custom data structure to store the results of a query
typedef struct {
    int id;
    char *name;
    int age;
} Person;

// A function to print the results of a query
void print_results(Person *person) {
    printf("ID: %d\n", person->id);
    printf("Name: %s\n", person->name);
    printf("Age: %d\n\n", person->age);
}

int main() {
    // Open the database
    sqlite3 *db;
    if (sqlite3_open("example.db", &db) != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Prepare the query
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, "SELECT * FROM people WHERE age > ?", -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Error preparing query: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Bind the age parameter
    int age = 21;
    if (sqlite3_bind_int(stmt, 1, age) != SQLITE_OK) {
        fprintf(stderr, "Error binding parameter: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Step through the results
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        // Get the column data
        int id = sqlite3_column_int(stmt, 0);
        char *name = (char *)sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);

        // Create a Person struct and store the data
        Person person = {id, name, age};

        // Print the results
        print_results(&person);
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return 0;
}