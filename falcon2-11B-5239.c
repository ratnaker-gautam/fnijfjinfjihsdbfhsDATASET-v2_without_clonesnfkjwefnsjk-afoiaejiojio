//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct budget {
    char name[50];
    double total_income;
    double total_expenses;
    double balance;
};

struct budget* create_budget(char* name, double income, double expenses) {
    struct budget* budget = (struct budget*) malloc(sizeof(struct budget));
    if (budget == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    strcpy(budget->name, name);
    budget->total_income = income;
    budget->total_expenses = expenses;
    budget->balance = income - expenses;
    return budget;
}

void print_budget(struct budget* budget) {
    printf("Name: %s\n", budget->name);
    printf("Total Income: $%.2f\n", budget->total_income);
    printf("Total Expenses: $%.2f\n", budget->total_expenses);
    printf("Balance: $%.2f\n", budget->balance);
}

void add_income(struct budget* budget, double amount) {
    budget->total_income += amount;
    budget->balance += amount;
}

void add_expense(struct budget* budget, double amount) {
    budget->total_expenses += amount;
    budget->balance -= amount;
}

int main() {
    struct budget* my_budget = create_budget("John Doe", 4000, 3000);
    printf("Budget created: %s\n", my_budget->name);
    print_budget(my_budget);
    add_income(my_budget, 500);
    add_expense(my_budget, 200);
    print_budget(my_budget);
    free(my_budget);
    return 0;
}