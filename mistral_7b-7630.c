//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_CATEGORIES 20
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    float amount;
    int category;
} Transaction;

float total_expenses = 0;
float total_savings = 0;
float total_net_worth = 0;
float expense_percentages[MAX_CATEGORIES] = {0};

int main() {
    int num_categories = 0;
    int num_transactions = 0;

    printf("Personal Finance Planner\n");

    while (num_categories < MAX_CATEGORIES) {
        printf("Enter category name (or 'q' to quit): ");
        scanf("%s", &((Transaction *) NULL)->name);

        if (strcmp(((Transaction *) NULL)->name, "q") == 0) {
            break;
        }

        expense_percentages[num_categories] = 0;
        num_categories++;
    }

    Transaction transactions[MAX_TRANSACTIONS];

    while (num_transactions < MAX_TRANSACTIONS) {
        printf("Enter transaction amount: ");
        scanf("%f", &transactions[num_transactions].amount);

        if (transactions[num_transactions].amount <= 0) {
            printf("Invalid transaction amount. Try again.\n");
            continue;
        }

        printf("Enter transaction category (0-%d): ", num_categories - 1);
        scanf("%d", &transactions[num_transactions].category);

        if (transactions[num_transactions].category < 0 || transactions[num_transactions].category >= num_categories) {
            printf("Invalid category number. Try again.\n");
            continue;
        }

        total_expenses += transactions[num_transactions].amount;
        expense_percentages[transactions[num_transactions].category] += transactions[num_transactions].amount;

        num_transactions++;
    }

    for (int i = 0; i < num_categories; i++) {
        printf("Category %s: %.2f%% of total expenses\n", expense_percentages[i] / total_expenses * 100, expense_percentages[i] / total_expenses * 100);
    }

    total_savings = total_net_worth - total_expenses;
    total_net_worth = total_expenses + total_savings;

    printf("\nTotal Expenses: %.2f\n", total_expenses);
    printf("Total Savings: %.2f\n", total_savings);
    printf("Total Net Worth: %.2f\n", total_net_worth);

    return 0;
}