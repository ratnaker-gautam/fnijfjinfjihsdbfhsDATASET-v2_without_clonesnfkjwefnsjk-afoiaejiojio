//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_CHARACTERS 100

struct expense {
    char name[MAX_CHARACTERS];
    float amount;
};

struct budget {
    char name[MAX_CHARACTERS];
    float income;
    struct expense expenses[MAX_EXPENSES];
    int num_expenses;
};

void add_expense(struct budget *budget, char *name, float amount) {
    if (budget->num_expenses >= MAX_EXPENSES) {
        printf("Error: Budget has reached maximum number of expenses.\n");
        return;
    }
    strcpy(budget->expenses[budget->num_expenses].name, name);
    budget->expenses[budget->num_expenses].amount = amount;
    budget->num_expenses++;
}

void remove_expense(struct budget *budget, int index) {
    if (index < 0 || index >= budget->num_expenses) {
        printf("Error: Invalid expense index.\n");
        return;
    }
    for (int i = index; i < budget->num_expenses - 1; i++) {
        strcpy(budget->expenses[i].name, budget->expenses[i+1].name);
        budget->expenses[i].amount = budget->expenses[i+1].amount;
    }
    budget->num_expenses--;
}

void print_expenses(struct budget *budget) {
    printf("Expenses:\n");
    for (int i = 0; i < budget->num_expenses; i++) {
        printf("%s: $%.2f\n", budget->expenses[i].name, budget->expenses[i].amount);
    }
}

int main() {
    struct budget budget;
    strcpy(budget.name, "John Doe");
    budget.income = 5000;

    add_expense(&budget, "Rent", 1500);
    add_expense(&budget, "Groceries", 400);
    add_expense(&budget, "Utilities", 200);
    add_expense(&budget, "Entertainment", 300);

    print_expenses(&budget);

    remove_expense(&budget, 2);

    print_expenses(&budget);

    return 0;
}