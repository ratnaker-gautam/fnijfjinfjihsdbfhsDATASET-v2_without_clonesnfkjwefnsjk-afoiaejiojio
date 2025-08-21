//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
    int date;
    int month;
    int year;
} expense;

void add_expense(expense* expenses, int num_expenses, char* name, float amt, int day, int month, int year) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }
    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amt;
    expenses[num_expenses].date = day;
    expenses[num_expenses].month = month;
    expenses[num_expenses].year = year;
    num_expenses++;
}

void print_expenses(expense* expenses, int num_expenses) {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s - $%.2f - %d/%d/%d\n", expenses[i].name, expenses[i].amount, expenses[i].date, expenses[i].month, expenses[i].year);
    }
}

void sort_expenses(expense* expenses, int num_expenses) {
    for (int i = 0; i < num_expenses - 1; i++) {
        for (int j = i + 1; j < num_expenses; j++) {
            if (expenses[j].date < expenses[i].date) {
                expense temp = expenses[i];
                expenses[i] = expenses[j];
                expenses[j] = temp;
            }
        }
    }
}

int main() {
    expense expenses[MAX_EXPENSES];
    int num_expenses = 0;

    add_expense(expenses, num_expenses, "Groceries", 50.00, 1, 1, 2022);
    add_expense(expenses, num_expenses, "Rent", 1000.00, 1, 1, 2022);
    add_expense(expenses, num_expenses, "Utilities", 150.00, 1, 1, 2022);

    printf("Unsorted expenses:\n");
    print_expenses(expenses, num_expenses);

    sort_expenses(expenses, num_expenses);

    printf("\nSorted expenses by date:\n");
    print_expenses(expenses, num_expenses);

    return 0;
}