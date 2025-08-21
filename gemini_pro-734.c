//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 10

// Define the database structure
typedef struct {
    char name[MAX_COLS];
    int age;
    double salary;
} Employee;

// Define the database
Employee database[MAX_ROWS];

// Initialize the database
void init_database() {
    for (int i = 0; i < MAX_ROWS; i++) {
        strcpy(database[i].name, "");
        database[i].age = 0;
        database[i].salary = 0.0;
    }
}

// Add a new employee to the database
void add_employee(char *name, int age, double salary) {
    // Find the first empty row in the database
    int i;
    for (i = 0; i < MAX_ROWS; i++) {
        if (strcmp(database[i].name, "") == 0) {
            break;
        }
    }

    // If there are no empty rows, return an error
    if (i == MAX_ROWS) {
        printf("Error: database is full\n");
        return;
    }

    // Add the new employee to the database
    strcpy(database[i].name, name);
    database[i].age = age;
    database[i].salary = salary;
}

// Print the database
void print_database() {
    for (int i = 0; i < MAX_ROWS; i++) {
        if (strcmp(database[i].name, "") != 0) {
            printf("%s, %d, %.2f\n", database[i].name, database[i].age, database[i].salary);
        }
    }
}

// Main function
int main() {
    // Initialize the database
    init_database();

    // Add some employees to the database
    add_employee("John Doe", 30, 50000.0);
    add_employee("Jane Doe", 25, 40000.0);
    add_employee("John Smith", 40, 60000.0);

    // Print the database
    print_database();

    return 0;
}