//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUDGET_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double amount;
    int is_expense;
} BudgetItem;

void add_budget_item(BudgetItem* budget, int num_items, char* name, double amount, int is_expense) {
    if (num_items >= MAX_BUDGET_ITEMS) {
        printf("Error: Budget is full.\n");
        return;
    }

    strcpy(budget[num_items].name, name);
    budget[num_items].amount = amount;
    budget[num_items].is_expense = is_expense;

    num_items++;
}

void display_budget(BudgetItem* budget, int num_items) {
    printf("Budget:\n");

    for (int i = 0; i < num_items; i++) {
        if (budget[i].is_expense) {
            printf("- %s: $%.2f\n", budget[i].name, budget[i].amount);
        } else {
            printf("+ %s: $%.2f\n", budget[i].name, budget[i].amount);
        }
    }

    printf("\nTotal Income: $%.2f\n", 0.0);
    printf("Total Expenses: $%.2f\n", 0.0);
    printf("Net Balance: $%.2f\n", 0.0);
}

int main() {
    BudgetItem budget[MAX_BUDGET_ITEMS];
    int num_items = 0;

    add_budget_item(budget, num_items, "Salary", 3000.00, 0);
    add_budget_item(budget, num_items, "Rent", 1000.00, 1);
    add_budget_item(budget, num_items, "Groceries", 200.00, 1);
    add_budget_item(budget, num_items, "Utilities", 150.00, 1);
    add_budget_item(budget, num_items, "Entertainment", 100.00, 1);

    display_budget(budget, num_items);

    return 0;
}