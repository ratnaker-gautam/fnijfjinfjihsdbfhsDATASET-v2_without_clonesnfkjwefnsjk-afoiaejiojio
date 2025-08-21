//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAX_TRANSACTIONS 10

struct Transaction {
    char description[50];
    int amount;
    struct Date {
        int day;
        int month;
        int year;
    } date;
};

struct Budget {
    int income;
    int expenses;
    struct Transaction transactions[MAX_TRANSACTIONS];
};

int main() {
    struct Budget budget;
    budget.income = 5000;
    budget.expenses = 2000;

    // Create some transactions
    struct Transaction transaction1;
    strcpy(transaction1.description, "Groceries");
    transaction1.amount = -500;
    transaction1.date.day = 1;
    transaction1.date.month = 1;
    transaction1.date.year = 2023;

    struct Transaction transaction2;
    strcpy(transaction2.description, "Eating out");
    transaction2.amount = -200;
    transaction2.date.day = 2;
    transaction2.date.month = 1;
    transaction2.date.year = 2023;

    struct Transaction transaction3;
    strcpy(transaction3.description, "Clothes");
    transaction3.amount = -300;
    transaction3.date.day = 3;
    transaction3.date.month = 1;
    transaction3.date.year = 2023;

    budget.transactions[0] = transaction1;
    budget.transactions[1] = transaction2;
    budget.transactions[2] = transaction3;

    // Print the budget
    printf("Income: $%d\n", budget.income);
    printf("Expenses: $%d\n", budget.expenses);
    printf("Transactions:\n");
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (budget.transactions[i].amount != 0) {
            printf("%s - $%d on %d/%d/%d\n", budget.transactions[i].description, budget.transactions[i].amount, budget.transactions[i].date.day, budget.transactions[i].date.month, budget.transactions[i].date.year);
        }
    }

    return 0;
}