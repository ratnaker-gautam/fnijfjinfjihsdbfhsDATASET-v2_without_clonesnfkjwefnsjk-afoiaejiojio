//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

// Define the structure for an expense item
typedef struct {
    char name[MAX_NAME_LEN];
    double cost;
    int category;
} expense_item_t;

// Function to add a new expense item
void add_expense(expense_item_t* items, int num_items, char* name, double cost, int category) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Too many expense items!\n");
        return;
    }

    strncpy(items[num_items].name, name, MAX_NAME_LEN);
    items[num_items].cost = cost;
    items[num_items].category = category;

    num_items++;
}

// Function to print all expense items
void print_expenses(expense_item_t* items, int num_items) {
    printf("Expense Report:\n");

    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - $%.2f (Category: %d)\n", i+1, items[i].name, items[i].cost, items[i].category);
    }
}

// Function to calculate the total cost of all expense items
double calculate_total_cost(expense_item_t* items, int num_items) {
    double total_cost = 0.0;

    for (int i = 0; i < num_items; i++) {
        total_cost += items[i].cost;
    }

    return total_cost;
}

int main() {
    expense_item_t items[MAX_ITEMS];
    int num_items = 0;

    // Add some sample expense items
    add_expense(items, num_items, "Rent", 1000.00, 1);
    add_expense(items, num_items, "Groceries", 200.00, 2);
    add_expense(items, num_items, "Entertainment", 50.00, 3);

    // Print the expense report
    print_expenses(items, num_items);

    // Calculate the total cost of all expense items
    double total_cost = calculate_total_cost(items, num_items);

    printf("\nTotal Cost: $%.2f\n", total_cost);

    return 0;
}