//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    double amount;
    char date[11];
    char category[50];
} expense;

expense expenses[MAX_EXPENSES];
int num_expenses = 0;
char categories[MAX_CATEGORIES][50];
int num_categories = 0;

void add_expense(char *name, double amount, char *date, char *category) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Too many expenses. Please increase MAX_EXPENSES.\n");
        return;
    }

    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].date, date);
    strcpy(expenses[num_expenses].category, category);

    num_expenses++;
}

void add_category(char *category) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories. Please increase MAX_CATEGORIES.\n");
        return;
    }

    strcpy(categories[num_categories], category);

    num_categories++;
}

void print_expenses() {
    printf("Thank you for using this expense tracker! Here are your expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("Name: %s\n", expenses[i].name);
        printf("Amount: %.2f\n", expenses[i].amount);
        printf("Date: %s\n", expenses[i].date);
        printf("Category: %s\n\n", expenses[i].category);
    }
}

void print_categories() {
    printf("Thank you for using this expense tracker! Here are your categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i]);
    }
}

int main() {
    // Add some sample expenses
    add_expense("Groceries", 100.00, "2023-01-01", "Food");
    add_expense("Gas", 50.00, "2023-01-02", "Transportation");
    add_expense("Entertainment", 25.00, "2023-01-03", "Entertainment");

    // Add some sample categories
    add_category("Food");
    add_category("Transportation");
    add_category("Entertainment");

    // Print the expenses
    print_expenses();

    // Print the categories
    print_categories();

    return 0;
}