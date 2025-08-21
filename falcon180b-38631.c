//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for each item in the menu
typedef struct {
    char name[50];
    float price;
} MenuItem;

// Define the structure for each table in the cafe
typedef struct {
    int tableNumber;
    float billAmount;
    int numItems;
    MenuItem items[10];
} Table;

// Function to add an item to the bill
void addItem(Table *table, MenuItem item) {
    table->numItems++;
    table->items[table->numItems - 1] = item;
    table->billAmount += item.price;
}

// Function to print the bill for a table
void printBill(Table table) {
    printf("Table %d:\n", table.tableNumber);
    printf("Bill Amount: $%.2f\n", table.billAmount);
    printf("Items:\n");
    for (int i = 0; i < table.numItems; i++) {
        printf("%s - $%.2f\n", table.items[i].name, table.items[i].price);
    }
}

// Function to clear the bill for a table
void clearBill(Table *table) {
    table->numItems = 0;
    table->billAmount = 0;
}

// Function to calculate the total revenue for the cafe
float calculateRevenue(Table tables[], int numTables) {
    float revenue = 0;
    for (int i = 0; i < numTables; i++) {
        revenue += tables[i].billAmount;
    }
    return revenue;
}

int main() {
    // Define the menu items
    MenuItem menuItems[] = {{"Coffee", 3.50}, {"Tea", 2.50}, {"Muffin", 2.00}, {"Donut", 1.50}};

    // Define the number of tables in the cafe
    int numTables = 5;

    // Initialize the tables
    Table tables[numTables];
    for (int i = 0; i < numTables; i++) {
        tables[i].tableNumber = i + 1;
        clearBill(&tables[i]);
    }

    // Simulate customers ordering items
    addItem(&tables[0], menuItems[0]);
    addItem(&tables[1], menuItems[1]);
    addItem(&tables[2], menuItems[2]);
    addItem(&tables[3], menuItems[0]);
    addItem(&tables[3], menuItems[3]);

    // Print the bills for each table
    for (int i = 0; i < numTables; i++) {
        printBill(tables[i]);
    }

    // Calculate the total revenue for the cafe
    float revenue = calculateRevenue(tables, numTables);
    printf("Total Revenue: $%.2f\n", revenue);

    return 0;
}