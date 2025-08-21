//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 20
#define MAX_EXPENSES 100
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
    int category;
} Expense;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int color;
} Category;

Category categories[MAX_CATEGORIES];
Expense expenses[MAX_EXPENSES];
int numCategories;
int numExpenses;

void addCategory(char* name, int color) {
    strcpy(categories[numCategories].name, name);
    categories[numCategories].color = color;
    numCategories++;
}

int getCategoryIndex(char* name) {
    for (int i = 0; i < numCategories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void addExpense(char* name, float amount, int category) {
    strcpy(expenses[numExpenses].name, name);
    expenses[numExpenses].amount = amount;
    expenses[numExpenses].category = category;
    numExpenses++;
}

void printExpenses() {
    for (int i = 0; i < numExpenses; i++) {
        printf("%-30s $%.2f %s\n", expenses[i].name, expenses[i].amount, categories[expenses[i].category].name);
    }
}

void printCategories() {
    for (int i = 0; i < numCategories; i++) {
        printf("%s (%d)\n", categories[i].name, categories[i].color);
    }
}

int main() {
    addCategory("Food", 1);
    addCategory("Transportation", 2);
    addCategory("Entertainment", 3);
    addCategory("Shopping", 4);
    addCategory("Utilities", 5);
    addExpense("Groceries", 50.00, 0);
    addExpense("Gas", 25.00, 1);
    addExpense("Movie Tickets", 20.00, 2);
    addExpense("Clothing", 75.00, 3);
    addExpense("Electric Bill", 100.00, 4);
    printExpenses();
    printCategories();
    return 0;
}