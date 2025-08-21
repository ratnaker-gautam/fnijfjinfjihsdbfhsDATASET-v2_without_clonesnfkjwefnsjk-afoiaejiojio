//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Expense {
    char name[50];
    int amount;
};

struct Expense expenses[50];
int num_expenses = 0;

void add_expense(const char *name, int amount) {
    struct Expense new_expense;
    strcpy(new_expense.name, name);
    new_expense.amount = amount;
    expenses[num_expenses] = new_expense;
    num_expenses++;
}

void view_expenses() {
    for (int i = 0; i < num_expenses; i++) {
        printf("Name: %s, Amount: %d\n", expenses[i].name, expenses[i].amount);
    }
}

void delete_expense(const char *name) {
    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].name, name) == 0) {
            for (int j = i; j < num_expenses - 1; j++) {
                expenses[j] = expenses[j + 1];
            }
            num_expenses--;
            break;
        }
    }
}

void calculate_total() {
    int total = 0;
    for (int i = 0; i < num_expenses; i++) {
        total += expenses[i].amount;
    }
    printf("Total expenses: %d\n", total);
}

int main() {
    add_expense("Groceries", 50);
    add_expense("Clothing", 100);
    add_expense("Transportation", 75);
    add_expense("Rent", 1200);

    view_expenses();

    delete_expense("Clothing");

    view_expenses();

    calculate_total();

    return 0;
}