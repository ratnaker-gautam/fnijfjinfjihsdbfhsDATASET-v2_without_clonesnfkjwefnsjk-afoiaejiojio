//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100

struct expense {
    char category[50];
    char description[100];
    double amount;
    time_t date;
};

struct category {
    char name[50];
    double total;
};

void add_expense(struct expense expenses[], int num_expenses, char category[50], char description[100], double amount) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: maximum number of expenses reached.\n");
        return;
    }

    strcpy(expenses[num_expenses].category, category);
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].date = time(NULL);

    num_expenses++;
}

void add_category(struct category categories[], int num_categories, char name[50]) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: maximum number of categories reached.\n");
        return;
    }

    strcpy(categories[num_categories].name, name);
    categories[num_categories].total = 0.0;

    num_categories++;
}

void display_categories(struct category categories[], int num_categories) {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: $%.2f\n", categories[i].name, categories[i].total);
    }
}

void display_expenses(struct expense expenses[], int num_expenses) {
    printf("\nExpenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s - %s - $%.2f - %s\n", expenses[i].category, expenses[i].description, expenses[i].amount, ctime(&expenses[i].date));
    }
}

int main() {
    struct expense expenses[MAX_EXPENSES];
    int num_expenses = 0;

    struct category categories[MAX_CATEGORIES];
    int num_categories = 0;

    add_category(categories, num_categories, "Food");
    add_category(categories, num_categories, "Entertainment");
    add_category(categories, num_categories, "Transportation");

    add_expense(expenses, num_expenses, "Food", "Groceries", 50.00);
    add_expense(expenses, num_expenses, "Entertainment", "Movie tickets", 20.00);
    add_expense(expenses, num_expenses, "Transportation", "Gas", 30.00);

    display_categories(categories, num_categories);
    display_expenses(expenses, num_expenses);

    return 0;
}