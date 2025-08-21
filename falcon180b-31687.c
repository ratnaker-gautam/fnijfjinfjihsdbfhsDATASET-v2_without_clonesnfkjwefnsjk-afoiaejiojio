//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 20
#define MAX_EXPENSES 100
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char category[MAX_NAME_LENGTH];
    float amount;
    time_t date;
} Expense;

void add_expense(Expense *expenses, int *num_expenses, char *name, char *category, float amount) {
    if (*num_expenses >= MAX_EXPENSES) {
        printf("Error: maximum number of expenses reached.\n");
        return;
    }

    strncpy(expenses[*num_expenses].name, name, MAX_NAME_LENGTH);
    strncpy(expenses[*num_expenses].category, category, MAX_NAME_LENGTH);
    expenses[*num_expenses].amount = amount;
    time(&expenses[*num_expenses].date);

    (*num_expenses)++;
}

void print_expenses(Expense *expenses, int num_expenses) {
    printf("Name\t\tCategory\tAmount\tDate\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%-20s\t%-20s\t%10.2f\t%s\n", expenses[i].name, expenses[i].category, expenses[i].amount, ctime(&expenses[i].date));
    }
}

int main() {
    Expense expenses[MAX_EXPENSES];
    int num_expenses = 0;

    char input[100];
    while (1) {
        printf("Enter expense (name category amount): ");
        scanf("%s", input);

        char *name = strtok(input, " ");
        char *category = strtok(NULL, " ");
        float amount = strtof(strtok(NULL, " "), NULL);

        add_expense(expenses, &num_expenses, name, category, amount);
    }

    printf("Total expenses: %d\n", num_expenses);
    print_expenses(expenses, num_expenses);

    return 0;
}