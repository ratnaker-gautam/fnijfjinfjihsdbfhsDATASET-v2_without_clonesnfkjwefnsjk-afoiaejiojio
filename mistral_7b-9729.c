//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    float amount;
} Account;

typedef struct {
    char name[50];
    Account income[10];
    Account expense[10];
    int incomeCount;
    int expenseCount;
} Budget;

void initBudget(Budget *budget) {
    strcpy(budget->name, "Personal Finance Planner");
    budget->incomeCount = 0;
    budget->expenseCount = 0;
}

void addIncome(Budget *budget, const char *name, float amount) {
    if (budget->incomeCount < 10) {
        strcpy(budget->income[budget->incomeCount].name, name);
        budget->income[budget->incomeCount].amount = amount;
        budget->incomeCount++;
    } else {
        printf("Error: Maximum income count reached.\n");
        exit(1);
    }
}

void addExpense(Budget *budget, const char *name, float amount) {
    if (budget->expenseCount < 10) {
        strcpy(budget->expense[budget->expenseCount].name, name);
        budget->expense[budget->expenseCount].amount = amount;
        budget->expenseCount++;
    } else {
        printf("Error: Maximum expense count reached.\n");
        exit(1);
    }
}

void printBudget(const Budget *budget) {
    printf("%s\n", budget->name);
    printf("Income:\n");
    for (int i = 0; i < budget->incomeCount; i++) {
        printf("%s: %.2f\n", budget->income[i].name, budget->income[i].amount);
    }
    printf("Expense:\n");
    for (int i = 0; i < budget->expenseCount; i++) {
        printf("%s: %.2f\n", budget->expense[i].name, budget->expense[i].amount);
    }
    float totalIncome = 0;
    for (int i = 0; i < budget->incomeCount; i++) {
        totalIncome += budget->income[i].amount;
    }
    float totalExpense = 0;
    for (int i = 0; i < budget->expenseCount; i++) {
        totalExpense += budget->expense[i].amount;
    }
    printf("Total Income: %.2f\n", totalIncome);
    printf("Total Expense: %.2f\n", totalExpense);
    if (totalIncome > totalExpense) {
        printf("You have a surplus of %.2f.\n", totalIncome - totalExpense);
    } else {
        printf("You have a deficit of %.2f.\n", totalExpense - totalIncome);
    }
}

int main() {
    Budget myBudget;
    initBudget(&myBudget);
    addIncome(&myBudget, "Salary", 3000.00);
    addIncome(&myBudget, "Bonus", 500.00);
    addExpense(&myBudget, "Rent", 1500.00);
    addExpense(&myBudget, "Groceries", 400.00);
    printBudget(&myBudget);
    return 0;
}