//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUDGET_ITEMS 100
#define MAX_BUDGET_CATEGORIES 20

typedef struct {
    char name[50];
    float amount;
} BudgetItem;

typedef struct {
    char name[50];
    int numItems;
    BudgetItem items[MAX_BUDGET_ITEMS];
} BudgetCategory;

void addBudgetItem(BudgetCategory* category, char* name, float amount) {
    int i;
    for (i = 0; i < category->numItems; i++) {
        if (strcmp(category->items[i].name, name) == 0) {
            category->items[i].amount += amount;
            return;
        }
    }
    strcpy(category->items[category->numItems].name, name);
    category->items[category->numItems].amount = amount;
    category->numItems++;
}

void printBudget(BudgetCategory* budget) {
    int i;
    printf("Budget:\n");
    for (i = 0; i < budget->numItems; i++) {
        printf("%s: $%.2f\n", budget->items[i].name, budget->items[i].amount);
    }
}

int main() {
    BudgetCategory budget;
    strcpy(budget.name, "Personal Budget");
    budget.numItems = 0;

    addBudgetItem(&budget, "Salary", 3000.00);
    addBudgetItem(&budget, "Rent", 1000.00);
    addBudgetItem(&budget, "Utilities", 200.00);
    addBudgetItem(&budget, "Groceries", 400.00);
    addBudgetItem(&budget, "Entertainment", 150.00);

    printBudget(&budget);

    return 0;
}