//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

// Define the structure for each expense item
typedef struct {
    char name[MAX_NAME_LEN];
    float amount;
    int date;
} ExpenseItem;

// Function to add a new expense item
void addItem(ExpenseItem* items, int count, char* name, float amount, int date) {
    // Check if there is space for a new item
    if (count >= MAX_ITEMS) {
        printf("Error: cannot add more than %d items!\n", MAX_ITEMS);
        return;
    }

    // Copy the name, amount, and date into the array
    strncpy(items[count].name, name, MAX_NAME_LEN);
    items[count].amount = amount;
    items[count].date = date;

    // Increment the count of items
    count++;
}

// Function to display all expense items
void displayItems(ExpenseItem* items, int count) {
    printf("Expense Items:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].amount, items[i].date);
    }
}

// Function to calculate the total amount spent
float calculateTotal(ExpenseItem* items, int count) {
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        total += items[i].amount;
    }
    return total;
}

int main() {
    // Initialize the array of expense items
    ExpenseItem items[MAX_ITEMS];
    int count = 0;

    // Add some example items
    addItem(items, count, "Groceries", 50.00, 20210101);
    addItem(items, count, "Rent", 1000.00, 20210115);
    addItem(items, count, "Utility Bill", 75.00, 20210120);

    // Display the items and total amount spent
    displayItems(items, count);
    float total = calculateTotal(items, count);
    printf("Total amount spent: $%.2f\n", total);

    return 0;
}