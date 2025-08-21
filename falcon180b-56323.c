//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float amount;
    int category;
} Expense;

void add_expense(Expense *expenses, int count, char name[50], float amount, int category) {
    if (count >= MAX_ITEMS) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    strcpy(expenses[count].name, name);
    expenses[count].amount = amount;
    expenses[count].category = category;

    count++;
}

void display_expenses(Expense *expenses, int count) {
    if (count == 0) {
        printf("No expenses added.\n");
        return;
    }

    printf("Expenses:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - $%.2f (Category %d)\n", expenses[i].name, expenses[i].amount, expenses[i].category);
    }
}

void calculate_total_expenses(Expense *expenses, int count, float *total_expenses, int category) {
    if (count == 0) {
        *total_expenses = 0;
        return;
    }

    *total_expenses = 0;
    for (int i = 0; i < count; i++) {
        if (expenses[i].category == category) {
            *total_expenses += expenses[i].amount;
        }
    }
}

int main() {
    Expense expenses[MAX_ITEMS];
    int count = 0;

    add_expense(expenses, count, "Rent", 1000.00, 1);
    add_expense(expenses, count, "Groceries", 200.00, 2);
    add_expense(expenses, count, "Entertainment", 50.00, 3);

    display_expenses(expenses, count);

    float total_expenses;
    calculate_total_expenses(expenses, count, &total_expenses, 1);
    printf("Total expenses for category 1: $%.2f\n", total_expenses);

    calculate_total_expenses(expenses, count, &total_expenses, 2);
    printf("Total expenses for category 2: $%.2f\n", total_expenses);

    calculate_total_expenses(expenses, count, &total_expenses, 3);
    printf("Total expenses for category 3: $%.2f\n", total_expenses);

    return 0;
}