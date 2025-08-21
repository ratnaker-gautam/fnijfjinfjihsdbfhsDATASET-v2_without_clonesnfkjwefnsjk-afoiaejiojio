//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define MAX_EXPENSES 100

typedef struct {
    char description[50];
    float amount;
    time_t date;
} Expense;

Expense expenses[MAX_EXPENSES];
int num_expenses = 0;

void add_expense(char *description, float amount, time_t date) {
    if (num_expenses == MAX_EXPENSES) {
        printf("Error: Too many expenses!\n");
        return;
    }

    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].date = date;
    num_expenses++;
}

void print_expenses() {
    for (int i = 0; i < num_expenses; i++) {
        printf("%s: $%.2f (%s)\n", expenses[i].description, expenses[i].amount, ctime(&expenses[i].date));
    }
}

float get_total_expenses() {
    float total = 0;
    for (int i = 0; i < num_expenses; i++) {
        total += expenses[i].amount;
    }
    return total;
}

int main() {
    add_expense("Groceries", 100, time(NULL));
    add_expense("Gas", 50, time(NULL));
    add_expense("Entertainment", 25, time(NULL));

    print_expenses();

    printf("Total expenses: $%.2f\n", get_total_expenses());

    return 0;
}