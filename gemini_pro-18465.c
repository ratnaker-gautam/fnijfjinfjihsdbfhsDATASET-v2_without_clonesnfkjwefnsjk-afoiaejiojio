//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100

typedef struct Expense {
    char *description;
    float amount;
    int category;
} Expense;

typedef struct Category {
    char *name;
    int budget;
} Category;

Category categories[] = {
    {"Food", 200},
    {"Entertainment", 100},
    {"Transportation", 150},
    {"Other", 100}
};

int num_categories = sizeof(categories) / sizeof(Category);

Expense expenses[MAX_EXPENSES];
int num_expenses = 0;

void add_expense(char *description, float amount, int category) {
    if (num_expenses == MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    expenses[num_expenses].description = strdup(description);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].category = category;

    num_expenses++;
}

void print_expenses() {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%d: %s - %.2f - %s\n", i + 1, expenses[i].description, expenses[i].amount, categories[expenses[i].category].name);
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%d: %s - %.2f\n", i + 1, categories[i].name, categories[i].budget);
    }
}

void main() {
    add_expense("Groceries", 50.00, 0);
    add_expense("Dinner out", 25.00, 0);
    add_expense("Movie tickets", 20.00, 1);
    add_expense("Gas", 30.00, 2);
    add_expense("Car payment", 200.00, 2);

    print_expenses();
    printf("\n");
    print_categories();

    free_all();
}

void free_all() {
    for (int i = 0; i < num_expenses; i++) {
        free(expenses[i].description);
    }
}