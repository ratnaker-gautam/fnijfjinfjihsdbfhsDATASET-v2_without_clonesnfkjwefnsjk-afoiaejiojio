//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>

// Define some constants
#define MAX_ROWS 100
#define MAX_COLUMNS 5

// Define a struct to represent a row in the database
typedef struct {
    char name[20];
    char age[5];
    char salary[10];
} Row;

// Define a struct to represent the database
typedef struct {
    Row rows[MAX_ROWS];
    int rows_count;
} Database;

// Function to add a new row to the database
void add_row(Database* db, char* name, char* age, char* salary) {
    // Check if there are enough rows in the database
    if (db->rows_count == MAX_ROWS) {
        printf("Database is full. Cannot add new row.\n");
        return;
    }

    // Copy the values from the input parameters to the row struct
    strcpy(db->rows[db->rows_count].name, name);
    strcpy(db->rows[db->rows_count].age, age);
    strcpy(db->rows[db->rows_count].salary, salary);

    // Increment the number of rows
    db->rows_count++;
}

// Function to delete a row from the database
void delete_row(Database* db, char* name) {
    // Search for the row with the given name
    int i;
    for (i = 0; i < db->rows_count; i++) {
        if (strcmp(db->rows[i].name, name) == 0) {
            // Copy the values from the row to be deleted to the last row
            strcpy(db->rows[i].name, db->rows[db->rows_count - 1].name);
            strcpy(db->rows[i].age, db->rows[db->rows_count - 1].age);
            strcpy(db->rows[i].salary, db->rows[db->rows_count - 1].salary);

            // Decrement the number of rows
            db->rows_count--;

            // Break the loop
            break;
        }
    }
}

// Function to print the contents of the database
void print_database(Database db) {
    int i;
    for (i = 0; i < db.rows_count; i++) {
        printf("Row %d: %s, %s, %s\n", i + 1, db.rows[i].name, db.rows[i].age, db.rows[i].salary);
    }
}

int main() {
    // Create a new database
    Database db;
    memset(&db, 0, sizeof(db));

    // Add some rows to the database
    add_row(&db, "Alice", "25", "100000");
    add_row(&db, "Bob", "35", "150000");
    add_row(&db, "Charlie", "45", "120000");

    // Print the contents of the database
    print_database(db);

    // Delete a row from the database
    delete_row(&db, "Alice");

    // Print the contents of the database again
    print_database(db);

    // Free the memory used by the database
    free(db.rows);

    return 0;
}