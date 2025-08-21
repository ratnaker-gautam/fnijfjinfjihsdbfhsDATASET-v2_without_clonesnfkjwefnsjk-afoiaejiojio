//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_INCOME 100

typedef struct {
    char name[50];
    float amount;
} Expense;

typedef struct {
    char name[50];
    float amount;
} Income;

void addExpense(Expense expenses[], int numExpenses, char name[], float amount) {
    if (numExpenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }
    strcpy(expenses[numExpenses].name, name);
    expenses[numExpenses].amount = amount;
    numExpenses++;
}

void addIncome(Income incomes[], int numIncomes, char name[], float amount) {
    if (numIncomes >= MAX_INCOME) {
        printf("Error: Maximum number of incomes reached.\n");
        return;
    }
    strcpy(incomes[numIncomes].name, name);
    incomes[numIncomes].amount = amount;
    numIncomes++;
}

void displayExpenses(Expense expenses[], int numExpenses) {
    printf("Expenses:\n");
    for (int i = 0; i < numExpenses; i++) {
        printf("%s - $%.2f\n", expenses[i].name, expenses[i].amount);
    }
}

void displayIncomes(Income incomes[], int numIncomes) {
    printf("Incomes:\n");
    for (int i = 0; i < numIncomes; i++) {
        printf("%s - $%.2f\n", incomes[i].name, incomes[i].amount);
    }
}

void calculateTotal(Expense expenses[], Income incomes[], int numExpenses, int numIncomes, float *total) {
    *total = 0;
    for (int i = 0; i < numExpenses; i++) {
        *total -= expenses[i].amount;
    }
    for (int i = 0; i < numIncomes; i++) {
        *total += incomes[i].amount;
    }
}

int main() {
    Expense expenses[MAX_EXPENSES];
    Income incomes[MAX_INCOME];
    int numExpenses = 0, numIncomes = 0;
    float total = 0;

    addExpense(expenses, numExpenses, "Rent", 1000);
    addExpense(expenses, numExpenses, "Groceries", 200);
    addExpense(expenses, numExpenses, "Utilities", 150);
    addExpense(expenses, numExpenses, "Car Payment", 300);
    addExpense(expenses, numExpenses, "Gas", 100);
    addExpense(expenses, numExpenses, "Entertainment", 50);

    addIncome(incomes, numIncomes, "Salary", 4000);
    addIncome(incomes, numIncomes, "Freelance", 500);

    displayExpenses(expenses, numExpenses);
    displayIncomes(incomes, numIncomes);

    calculateTotal(expenses, incomes, numExpenses, numIncomes, &total);
    printf("Total Expenses: $%.2f\n", total);

    return 0;
}