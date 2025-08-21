//MISTRAL-7B DATASET v1.0 Category: Expense Tracker ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT 10000

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
} Expense;

Expense expenses[MAX_EXPENSES];
int current_expense = 0;

void add_expense(const char *name, float amount) {
    if (current_expense >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    strcpy(expenses[current_expense].name, name);
    expenses[current_expense].amount = amount;
    current_expense++;
}

void print_expenses() {
    printf("\nExpenses:\n");
    for (int i = 0; i < current_expense; i++) {
        printf("%s: %.2f\n", expenses[i].name, expenses[i].amount);
    }
}

int main() {
    // Initialize Romeo and Juliet's accounts
    float romeo_balance = 0.0;
    float juliet_balance = 0.0;

    // Romeo's expenses
    add_expense("Rose", 20.5);
    add_expense("Sonnet book", 15.99);
    add_expense("Dagger", 50.0);

    // Juliet's expenses
    add_expense("Balcony flowers", 35.0);
    add_expense("Gown", 200.0);
    add_expense("Poison", 10.0);

    // Print expenses
    print_expenses();

    // Romeo and Juliet's accounts balance
    romeo_balance += 20.5 + 15.99 + 50.0;
    juliet_balance += 35.0 + 200.0 + 10.0;

    printf("\nRomeo's balance: %.2f\n", romeo_balance);
    printf("Juliet's balance: %.2f\n", juliet_balance);

    // Love conquers all
    romeo_balance -= 50.0;
    juliet_balance += 50.0;

    printf("\nRomeo's balance after gift: %.2f\n", romeo_balance);
    printf("Juliet's balance after gift: %.2f\n", juliet_balance);

    return 0;
}