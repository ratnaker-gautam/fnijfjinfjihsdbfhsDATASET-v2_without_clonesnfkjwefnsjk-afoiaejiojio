//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUDGET_ITEMS 100
#define MAX_BUDGET_NAME_LEN 50

typedef struct {
    char name[MAX_BUDGET_NAME_LEN];
    float amount;
} budget_item_t;

void add_budget_item(budget_item_t* budget, int num_items, const char* name, float amount) {
    if (num_items >= MAX_BUDGET_ITEMS) {
        printf("Error: Maximum budget items reached.\n");
        return;
    }

    strncpy(budget[num_items].name, name, MAX_BUDGET_NAME_LEN);
    budget[num_items].amount = amount;
    num_items++;
}

void display_budget(budget_item_t* budget, int num_items) {
    printf("Budget:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: $%.2f\n", budget[i].name, budget[i].amount);
    }
}

void main() {
    budget_item_t budget[MAX_BUDGET_ITEMS];
    int num_items = 0;

    add_budget_item(budget, num_items, "Rent", 1000);
    add_budget_item(budget, num_items, "Utilities", 200);
    add_budget_item(budget, num_items, "Groceries", 300);
    add_budget_item(budget, num_items, "Entertainment", 100);

    display_budget(budget, num_items);

    float total_income = 4000;
    float total_expenses = 0;

    for (int i = 0; i < num_items; i++) {
        total_expenses += budget[i].amount;
    }

    printf("\nTotal Income: $%.2f\n", total_income);
    printf("Total Expenses: $%.2f\n", total_expenses);

    if (total_expenses > total_income) {
        printf("Warning: Expenses exceed income.\n");
    } else {
        printf("Budget balanced.\n");
    }
}