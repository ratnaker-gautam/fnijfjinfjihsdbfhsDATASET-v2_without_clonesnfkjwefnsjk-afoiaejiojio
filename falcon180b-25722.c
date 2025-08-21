//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000
#define MAX_EXPENSE_NAME 100
#define MAX_EXPENSE_VALUE 1000

typedef struct {
    char name[MAX_EXPENSE_NAME];
    int value;
} Expense;

typedef struct {
    char name[MAX_CATEGORIES];
    int numItems;
    Expense items[MAX_ITEMS];
} Category;

void addExpense(Category* category, char* name, int value) {
    Expense* newExpense = (Expense*)malloc(sizeof(Expense));
    strcpy(newExpense->name, name);
    newExpense->value = value;
    category->items[category->numItems++] = *newExpense;
}

void printCategory(Category* category) {
    printf("Category: %s\n", category->name);
    for (int i = 0; i < category->numItems; i++) {
        printf("Item: %s - $%d\n", category->items[i].name, category->items[i].value);
    }
}

int main() {
    Category groceries;
    strcpy(groceries.name, "Groceries");
    addExpense(&groceries, "Milk", 3);
    addExpense(&groceries, "Bread", 2);
    addExpense(&groceries, "Eggs", 1);

    Category bills;
    strcpy(bills.name, "Bills");
    addExpense(&bills, "Rent", 1000);
    addExpense(&bills, "Electricity", 50);
    addExpense(&bills, "Internet", 75);

    printCategory(&groceries);
    printCategory(&bills);

    return 0;
}