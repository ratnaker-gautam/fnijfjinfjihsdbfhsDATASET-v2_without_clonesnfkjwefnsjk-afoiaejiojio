//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUDGET_ITEMS 100

typedef struct {
    char name[50];
    float amount;
} BudgetItem;

void addBudgetItem(BudgetItem* budget, int count, char* name, float amount) {
    if (count >= MAX_BUDGET_ITEMS) {
        printf("Error: Maximum budget items reached!\n");
        return;
    }

    strcpy(budget[count].name, name);
    budget[count].amount = amount;
    count++;
}

void printBudget(BudgetItem* budget, int count) {
    printf("Budget:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: $%.2f\n", budget[i].name, budget[i].amount);
    }
}

void main() {
    BudgetItem budget[MAX_BUDGET_ITEMS];
    int count = 0;

    addBudgetItem(budget, count, "Rent", 1000);
    addBudgetItem(budget, count, "Groceries", 200);
    addBudgetItem(budget, count, "Utilities", 150);
    addBudgetItem(budget, count, "Entertainment", 50);

    printf("Monthly Budget:\n");
    printBudget(budget, count);

    float income = 3000;
    float totalExpenses = 0;

    for (int i = 0; i < count; i++) {
        totalExpenses += budget[i].amount;
    }

    float savings = income - totalExpenses;

    printf("\nSavings: $%.2f\n", savings);
}