//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 10

// Define the database structure
typedef struct {
    char name[20];
    int age;
    char city[20];
} person;

// Define the database
person database[MAX_ROWS][MAX_COLS];

// Initialize the database
void init_database() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            strcpy(database[i][j].name, "");
            database[i][j].age = 0;
            strcpy(database[i][j].city, "");
        }
    }
}

// Insert a record into the database
void insert_record(int row, int col, char *name, int age, char *city) {
    strcpy(database[row][col].name, name);
    database[row][col].age = age;
    strcpy(database[row][col].city, city);
}

// Print the database
void print_database() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%s\t%d\t%s\n", database[i][j].name, database[i][j].age, database[i][j].city);
        }
    }
}

// Main function
int main() {
    // Initialize the database
    init_database();

    // Insert some records into the database
    insert_record(0, 0, "John", 30, "New York");
    insert_record(0, 1, "Jane", 25, "Boston");
    insert_record(0, 2, "Tom", 40, "Los Angeles");

    // Print the database
    print_database();

    return 0;
}