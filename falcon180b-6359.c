//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100

// Structure for a single row in the database
typedef struct {
    int id;
    char name[50];
    char address[100];
    int phone;
} Row;

// Function to add a new row to the database
void addRow(Row *database, int numRows, int id, char *name, char *address, int phone) {
    if (numRows >= MAX_ROWS) {
        printf("Error: Database is full.\n");
        return;
    }

    database[numRows].id = id;
    strcpy(database[numRows].name, name);
    strcpy(database[numRows].address, address);
    database[numRows].phone = phone;

    numRows++;
}

// Function to display all rows in the database
void displayRows(Row *database, int numRows) {
    printf("ID\tName\tAddress\tPhone\n");
    for (int i = 0; i < numRows; i++) {
        printf("%d\t%s\t%s\t%d\n", database[i].id, database[i].name, database[i].address, database[i].phone);
    }
}

// Function to search for a row in the database by ID
int searchRow(Row *database, int numRows, int id) {
    for (int i = 0; i < numRows; i++) {
        if (database[i].id == id) {
            return i;
        }
    }

    return -1;
}

int main() {
    Row database[MAX_ROWS];
    int numRows = 0;

    // Add some rows to the database
    addRow(database, numRows, 1, "John Doe", "123 Main St.", 5551234);
    addRow(database, numRows, 2, "Jane Smith", "456 Maple Ave.", 5555678);

    // Display all rows in the database
    displayRows(database, numRows);

    // Search for a row by ID
    int rowIndex = searchRow(database, numRows, 2);
    if (rowIndex!= -1) {
        printf("Found row with ID %d:\n", database[rowIndex].id);
        printf("Name: %s\n", database[rowIndex].name);
        printf("Address: %s\n", database[rowIndex].address);
        printf("Phone: %d\n", database[rowIndex].phone);
    } else {
        printf("Row not found.\n");
    }

    return 0;
}