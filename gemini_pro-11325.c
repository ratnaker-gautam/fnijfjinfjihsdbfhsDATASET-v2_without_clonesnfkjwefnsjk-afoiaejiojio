//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100

typedef struct {
    char description[50];
    float amount;
    char category[20];
    char date[11];
} Expense;

Expense expenses[MAX_EXPENSES];
int num_expenses = 0;

void add_expense(char *description, float amount, char *category, char *date) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Too many expenses. Increase MAX_EXPENSES.\n");
        return;
    }

    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].category, category);
    strcpy(expenses[num_expenses].date, date);

    num_expenses++;
}

void print_expenses() {
    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%f\t%s\t%s\n", expenses[i].description, expenses[i].amount, expenses[i].category, expenses[i].date);
    }
}

void sort_expenses_by_amount() {
    for (int i = 0; i < num_expenses - 1; i++) {
        for (int j = i + 1; j < num_expenses; j++) {
            if (expenses[i].amount > expenses[j].amount) {
                Expense temp = expenses[i];
                expenses[i] = expenses[j];
                expenses[j] = temp;
            }
        }
    }
}

void sort_expenses_by_category() {
    for (int i = 0; i < num_expenses - 1; i++) {
        for (int j = i + 1; j < num_expenses; j++) {
            if (strcmp(expenses[i].category, expenses[j].category) > 0) {
                Expense temp = expenses[i];
                expenses[i] = expenses[j];
                expenses[j] = temp;
            }
        }
    }
}

void sort_expenses_by_date() {
    for (int i = 0; i < num_expenses - 1; i++) {
        for (int j = i + 1; j < num_expenses; j++) {
            if (strcmp(expenses[i].date, expenses[j].date) > 0) {
                Expense temp = expenses[i];
                expenses[i] = expenses[j];
                expenses[j] = temp;
            }
        }
    }
}

int main() {
    // Add some sample expenses
    add_expense("Coffee", 2.50, "Food", "2023-03-08");
    add_expense("Gas", 20.00, "Transportation", "2023-03-10");
    add_expense("Movie", 10.00, "Entertainment", "2023-03-12");
    add_expense("Groceries", 50.00, "Food", "2023-03-15");
    add_expense("Rent", 1000.00, "Housing", "2023-03-20");
    add_expense("Car payment", 250.00, "Transportation", "2023-03-22");
    add_expense("Phone bill", 75.00, "Utilities", "2023-03-25");
    add_expense("Internet bill", 50.00, "Utilities", "2023-03-27");

    // Print the expenses
    printf("Unsorted expenses:\n");
    print_expenses();

    // Sort the expenses by amount
    sort_expenses_by_amount();
    printf("\nExpenses sorted by amount:\n");
    print_expenses();

    // Sort the expenses by category
    sort_expenses_by_category();
    printf("\nExpenses sorted by category:\n");
    print_expenses();

    // Sort the expenses by date
    sort_expenses_by_date();
    printf("\nExpenses sorted by date:\n");
    print_expenses();

    return 0;
}