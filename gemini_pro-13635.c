//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_CATEGORIES 10

struct expense {
    char* description;
    double amount;
    char* category;
    struct tm* date;
};

struct category {
    char* name;
    double total;
};

struct expense_tracker {
    struct expense expenses[MAX_EXPENSES];
    int num_expenses;
    struct category categories[MAX_CATEGORIES];
    int num_categories;
};

void add_expense(struct expense_tracker* tracker, char* description, double amount, char* category, struct tm* date) {
    if (tracker->num_expenses == MAX_EXPENSES) {
        fprintf(stderr, "Error: Too many expenses\n");
        return;
    }

    struct expense* expense = &tracker->expenses[tracker->num_expenses++];
    expense->description = strdup(description);
    expense->amount = amount;
    expense->category = strdup(category);
    expense->date = date;

    int category_index = -1;
    for (int i = 0; i < tracker->num_categories; i++) {
        if (strcmp(tracker->categories[i].name, category) == 0) {
            category_index = i;
            break;
        }
    }

    if (category_index == -1) {
        if (tracker->num_categories == MAX_CATEGORIES) {
            fprintf(stderr, "Error: Too many categories\n");
            return;
        }

        struct category* new_category = &tracker->categories[tracker->num_categories++];
        new_category->name = strdup(category);
        new_category->total = 0;
        category_index = tracker->num_categories - 1;
    }

    tracker->categories[category_index].total += amount;
}

void print_expenses(struct expense_tracker* tracker) {
    printf("Expenses:\n");
    for (int i = 0; i < tracker->num_expenses; i++) {
        struct expense* expense = &tracker->expenses[i];
        printf("  - %s: %f (%s, %s)\n", expense->description, expense->amount, expense->category, asctime(expense->date));
    }
}

void print_categories(struct expense_tracker* tracker) {
    printf("Categories:\n");
    for (int i = 0; i < tracker->num_categories; i++) {
        struct category* category = &tracker->categories[i];
        printf("  - %s: %f\n", category->name, category->total);
    }
}

int main() {
    struct expense_tracker tracker;
    tracker.num_expenses = 0;
    tracker.num_categories = 0;

    add_expense(&tracker, "Groceries", 50.00, "Food", gmtime(0));
    add_expense(&tracker, "Gas", 20.00, "Transportation", gmtime(0));
    add_expense(&tracker, "Rent", 1000.00, "Housing", gmtime(0));
    add_expense(&tracker, "Utilities", 150.00, "Housing", gmtime(0));
    add_expense(&tracker, "Entertainment", 50.00, "Entertainment", gmtime(0));

    print_expenses(&tracker);
    print_categories(&tracker);

    return 0;
}