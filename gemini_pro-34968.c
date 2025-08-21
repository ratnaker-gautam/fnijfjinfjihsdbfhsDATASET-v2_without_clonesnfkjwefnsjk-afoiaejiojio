//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct budget {
    char name[32];
    float amount;
};

struct transaction {
    char description[64];
    float amount;
};

struct profile {
    char name[32];
    float income;
    float expenses;
    float savings;
    struct budget budgets[10];
    struct transaction transactions[100];
    int num_budgets;
    int num_transactions;
};

void print_profile(struct profile *p) {
    printf("Name: %s\n", p->name);
    printf("Income: %f\n", p->income);
    printf("Expenses: %f\n", p->expenses);
    printf("Savings: %f\n", p->savings);
    printf("Budgets:\n");
    for (int i = 0; i < p->num_budgets; i++) {
        printf("\t%s: %f\n", p->budgets[i].name, p->budgets[i].amount);
    }
    printf("Transactions:\n");
    for (int i = 0; i < p->num_transactions; i++) {
        printf("\t%s: %f\n", p->transactions[i].description, p->transactions[i].amount);
    }
}

int main() {
    struct profile p = {
        .name = "John Doe",
        .income = 5000,
        .expenses = 2000,
        .savings = 1000,
        .num_budgets = 0,
        .num_transactions = 0
    };

    // Add a budget
    strcpy(p.budgets[p.num_budgets].name, "Groceries");
    p.budgets[p.num_budgets].amount = 500;
    p.num_budgets++;

    // Add a transaction
    strcpy(p.transactions[p.num_transactions].description, "Groceries");
    p.transactions[p.num_transactions].amount = -100;
    p.num_transactions++;

    // Print the profile
    print_profile(&p);

    return 0;
}