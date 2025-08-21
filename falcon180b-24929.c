//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    float amount;
    char category[50];
} Expense;

void addExpense(Expense expenses[], int numExpenses, char category[], char name[], float amount) {
    if (numExpenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    int index = numExpenses;
    strcpy(expenses[index].category, category);
    strcpy(expenses[index].name, name);
    expenses[index].amount = amount;

    numExpenses++;
}

void printExpenses(Expense expenses[], int numExpenses) {
    printf("Expenses:\n");
    for (int i = 0; i < numExpenses; i++) {
        printf("Category: %s\nName: %s\nAmount: $%.2f\n", expenses[i].category, expenses[i].name, expenses[i].amount);
    }
}

void main() {
    Expense expenses[MAX_EXPENSES];
    int numExpenses = 0;

    addExpense(expenses, numExpenses, "Food", "Grocery Shopping", 100.50);
    addExpense(expenses, numExpenses, "Food", "Eating Out", 25.75);
    addExpense(expenses, numExpenses, "Entertainment", "Movie Tickets", 15.00);
    addExpense(expenses, numExpenses, "Entertainment", "Video Game", 50.00);
    addExpense(expenses, numExpenses, "Clothing", "Shoes", 75.00);

    printf("Expenses by Category:\n");
    for (int i = 0; i < numExpenses; i++) {
        if (strcmp(expenses[i].category, "Food") == 0) {
            printf("Food:\n");
            printExpenses(expenses, numExpenses);
        }
        else if (strcmp(expenses[i].category, "Entertainment") == 0) {
            printf("Entertainment:\n");
            printExpenses(expenses, numExpenses);
        }
        else if (strcmp(expenses[i].category, "Clothing") == 0) {
            printf("Clothing:\n");
            printExpenses(expenses, numExpenses);
        }
    }
}