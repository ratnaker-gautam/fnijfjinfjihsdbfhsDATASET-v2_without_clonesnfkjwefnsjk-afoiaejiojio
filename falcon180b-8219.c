//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 10

// Struct for expense items
typedef struct {
    char name[MAX_NAME_LEN];
    char amount[MAX_AMOUNT_LEN];
} expense_item_t;

int main() {
    int num_items = 0;
    expense_item_t items[MAX_ITEMS];

    // Initialize all items to empty
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(items[i].name, "");
        strcpy(items[i].amount, "");
    }

    while (1) {
        printf("\nEnter expense name: ");
        fgets(items[num_items].name, MAX_NAME_LEN, stdin);
        printf("Enter expense amount: ");
        fgets(items[num_items].amount, MAX_AMOUNT_LEN, stdin);

        // Convert amount to float
        float amount = strtof(items[num_items].amount, NULL);

        // Check if amount is valid
        if (amount <= 0) {
            printf("Invalid amount. Try again.\n");
            continue;
        }

        num_items++;

        // Check if we've reached the maximum number of items
        if (num_items == MAX_ITEMS) {
            printf("Maximum number of items reached. Exiting.\n");
            break;
        }
    }

    // Print out total expenses
    float total_expenses = 0;
    printf("\nTotal Expenses:\n");
    for (int i = 0; i < num_items; i++) {
        float item_expense = strtof(items[i].amount, NULL);
        total_expenses += item_expense;
        printf("%s: $%.2f\n", items[i].name, item_expense);
    }
    printf("Total Expenses: $%.2f\n", total_expenses);

    return 0;
}