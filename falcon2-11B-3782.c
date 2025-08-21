//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    double income;
    double expenses;
    double savings;
} Account;

typedef struct {
    Account account1;
    Account account2;
    Account account3;
} AccountArray;

void createAccountArray(AccountArray* array) {
    array->account1.income = 1000;
    array->account1.expenses = 500;
    array->account1.savings = 500;

    array->account2.income = 2000;
    array->account2.expenses = 1000;
    array->account2.savings = 1000;

    array->account3.income = 3000;
    array->account3.expenses = 1500;
    array->account3.savings = 1500;
}

void displayAccounts(AccountArray* array) {
    printf("Income: %lf\n", array->account1.income);
    printf("Expenses: %lf\n", array->account1.expenses);
    printf("Savings: %lf\n\n", array->account1.savings);

    printf("Income: %lf\n", array->account2.income);
    printf("Expenses: %lf\n", array->account2.expenses);
    printf("Savings: %lf\n\n", array->account2.savings);

    printf("Income: %lf\n", array->account3.income);
    printf("Expenses: %lf\n", array->account3.expenses);
    printf("Savings: %lf\n\n", array->account3.savings);
}

int main() {
    AccountArray accounts;
    createAccountArray(&accounts);
    displayAccounts(&accounts);

    return 0;
}