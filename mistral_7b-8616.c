//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 50
#define MONTHS_IN_YEAR 12

typedef struct {
    char name[50];
    float amount;
    int month;
} ExpenseItem;

typedef struct {
    char name[50];
    ExpenseItem items[MAX_ITEMS];
    int numItems;
} Category;

typedef struct {
    Category categories[MAX_CATEGORIES];
    int numCategories;
    float totalExpenses;
} Budget;

void addExpense(Budget *budget, const char *categoryName, float amount, int month) {
    for (int i = 0; i < budget->numCategories; ++i) {
        if (strcmp(budget->categories[i].name, categoryName) == 0) {
            if (budget->categories[i].numItems < MAX_ITEMS) {
                budget->categories[i].items[budget->categories[i].numItems].amount = amount;
                budget->categories[i].items[budget->categories[i].numItems].month = month;
                ++(budget->categories[i].numItems);
                budget->totalExpenses += amount;
                return;
            }
        }
    }

    for (int i = 0; i < MAX_CATEGORIES; ++i) {
        if (strlen(budget->categories[i].name) == 0) {
            strcpy(budget->categories[i].name, categoryName);
            budget->categories[i].numItems = 1;
            budget->categories[i].items[0].amount = amount;
            budget->categories[i].items[0].month = month;
            budget->totalExpenses += amount;
            ++(budget->numCategories);
            return;
        }
    }

    fprintf(stderr, "Could not add expense to any category.\n");
    exit(1);
}

void printBudget(const Budget *budget) {
    printf("Budget:\n");
    printf("Total Expenses: %.2f\n", budget->totalExpenses);

    printf("\nCategories:\n");
    for (int i = 0; i < budget->numCategories; ++i) {
        printf("%s:\n", budget->categories[i].name);
        for (int j = 0; j < budget->categories[i].numItems; ++j) {
            printf("  %s (%d): %.2f\n", budget->categories[i].items[j].name, budget->categories[i].items[j].month, budget->categories[i].items[j].amount);
        }
    }
}

int main() {
    Budget budget = {0};

    addExpense(&budget, "Groceries", 250.0, 1);
    addExpense(&budget, "Gas", 50.0, 1);
    addExpense(&budget, "Rent", 1000.0, 1);
    addExpense(&budget, "Utilities", 150.0, 1);

    addExpense(&budget, "Groceries", 300.0, 2);
    addExpense(&budget, "Gas", 60.0, 2);

    addExpense(&budget, "Rent", 1050.0, 2);

    addExpense(&budget, "Utilities", 200.0, 3);

    addExpense(&budget, "Groceries", 225.0, 3);

    printBudget(&budget);

    return 0;
}