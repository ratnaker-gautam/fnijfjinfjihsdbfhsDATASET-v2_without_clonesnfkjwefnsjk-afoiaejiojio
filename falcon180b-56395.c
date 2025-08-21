//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses and incomes
#define MAX_EXPENSES 100
#define MAX_INCOMES 100

// Define the structure for expenses and incomes
typedef struct {
    char description[100];
    float amount;
} Expense;

typedef struct {
    char description[100];
    float amount;
} Income;

// Define the structure for the personal finance planner
typedef struct {
    Expense expenses[MAX_EXPENSES];
    Income incomes[MAX_INCOMES];
    float totalExpenses;
    float totalIncomes;
    float balance;
} PersonalFinancePlanner;

// Function to add an expense to the planner
void addExpense(PersonalFinancePlanner *planner, char *description, float amount) {
    int index = 0;

    // Find an empty slot to add the expense
    while (index < MAX_EXPENSES && planner->expenses[index].description[0]!= '\0') {
        index++;
    }

    // Add the expense to the planner
    strcpy(planner->expenses[index].description, description);
    planner->expenses[index].amount = amount;
    planner->totalExpenses += amount;
}

// Function to add an income to the planner
void addIncome(PersonalFinancePlanner *planner, char *description, float amount) {
    int index = 0;

    // Find an empty slot to add the income
    while (index < MAX_INCOMES && planner->incomes[index].description[0]!= '\0') {
        index++;
    }

    // Add the income to the planner
    strcpy(planner->incomes[index].description, description);
    planner->incomes[index].amount = amount;
    planner->totalIncomes += amount;
}

// Function to print the planner
void printPlanner(PersonalFinancePlanner *planner) {
    printf("Personal Finance Planner\n");
    printf("=========================\n");
    printf("Expenses:\n");
    for (int i = 0; i < MAX_EXPENSES; i++) {
        if (planner->expenses[i].description[0]!= '\0') {
            printf("%s: $%.2f\n", planner->expenses[i].description, planner->expenses[i].amount);
        }
    }
    printf("\nIncomes:\n");
    for (int i = 0; i < MAX_INCOMES; i++) {
        if (planner->incomes[i].description[0]!= '\0') {
            printf("%s: $%.2f\n", planner->incomes[i].description, planner->incomes[i].amount);
        }
    }
    printf("\nTotal Expenses: $%.2f\n", planner->totalExpenses);
    printf("Total Incomes: $%.2f\n", planner->totalIncomes);
    printf("Balance: $%.2f\n", planner->balance);
}

// Main function
int main() {
    PersonalFinancePlanner planner;
    planner.totalExpenses = 0;
    planner.totalIncomes = 0;
    planner.balance = 0;

    // Add expenses and incomes
    addExpense(&planner, "Rent", 1000);
    addExpense(&planner, "Utilities", 200);
    addExpense(&planner, "Groceries", 400);
    addExpense(&planner, "Entertainment", 100);
    addIncome(&planner, "Salary", 3000);

    // Print the planner
    printPlanner(&planner);

    return 0;
}