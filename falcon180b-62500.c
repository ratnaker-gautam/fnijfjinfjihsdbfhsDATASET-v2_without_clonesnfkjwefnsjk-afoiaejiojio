//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX_EXPENSES 100
#define MAX_CATEGORIES 10

struct expense {
    char category[50];
    float amount;
};

struct expense expenses[MAX_EXPENSES];
int num_expenses = 0;

void add_expense(char category[], float amount) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Expense limit reached.\n");
        return;
    }

    strcpy(expenses[num_expenses].category, category);
    expenses[num_expenses].amount = amount;
    num_expenses++;
}

void display_expenses() {
    printf("Expenses:\n");

    for (int i = 0; i < num_expenses; i++) {
        printf("%s: $%.2f\n", expenses[i].category, expenses[i].amount);
    }
}

void add_category(char category[]) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Expense limit reached.\n");
        return;
    }

    strcpy(expenses[num_expenses].category, category);
    num_expenses++;
}

void display_categories() {
    printf("Categories:\n");

    for (int i = 0; i < num_expenses; i++) {
        printf("%s\n", expenses[i].category);
    }
}

int main() {
    printf("Romeo and Juliet's Expense Tracker\n");
    printf("---------------------------------\n");

    add_category("Food");
    add_category("Clothing");
    add_category("Entertainment");

    add_expense("Food", 50.00);
    add_expense("Clothing", 100.00);
    add_expense("Entertainment", 25.00);

    display_categories();
    display_expenses();

    return 0;
}