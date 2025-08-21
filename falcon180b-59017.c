//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUDGET_ITEMS 100
#define MAX_BUDGET_NAME_LENGTH 50
#define MAX_BUDGET_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_BUDGET_NAME_LENGTH];
    char amount[MAX_BUDGET_AMOUNT_LENGTH];
} budget_item;

int main() {
    int num_items;
    budget_item budget[MAX_BUDGET_ITEMS];
    char input[100];
    int i;

    // Initialize budget items
    for (i = 0; i < MAX_BUDGET_ITEMS; i++) {
        strcpy(budget[i].name, "");
        strcpy(budget[i].amount, "0");
    }

    // Get number of budget items from user
    printf("Enter the number of budget items: ");
    scanf("%d", &num_items);

    // Get budget items from user
    printf("Enter budget items (name amount):\n");
    for (i = 0; i < num_items; i++) {
        scanf("%s %s", input, input);
        strcpy(budget[i].name, input);
        strcpy(budget[i].amount, input);
    }

    // Calculate total income and expenses
    double total_income = 0;
    double total_expenses = 0;
    for (i = 0; i < num_items; i++) {
        if (strcmp(budget[i].amount, "-") == 0) {
            total_expenses += atof(budget[i].amount);
        } else {
            total_income += atof(budget[i].amount);
        }
    }

    // Print budget summary
    printf("Budget Summary:\n");
    printf("Total Income: $%.2f\n", total_income);
    printf("Total Expenses: $%.2f\n", total_expenses);
    printf("Net Income: $%.2f\n", total_income - total_expenses);

    return 0;
}