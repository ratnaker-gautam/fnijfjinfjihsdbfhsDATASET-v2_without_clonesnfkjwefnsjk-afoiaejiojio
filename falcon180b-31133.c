//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_EXPENSES 1000

struct expense {
    char category[50];
    char description[100];
    double amount;
    int date;
};

struct category {
    char name[50];
    int id;
};

void add_category(struct category* categories, int num_categories, char* name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            printf("Category already exists.\n");
            return;
        }
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].id = num_categories;
    num_categories++;
}

int get_category_id(struct category* categories, int num_categories, char* name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return categories[i].id;
        }
    }
    return -1;
}

void add_expense(struct expense* expenses, int num_expenses, struct category* categories, int num_categories, char* category, char* description, double amount, int date) {
    int category_id = get_category_id(categories, num_categories, category);
    if (category_id == -1) {
        add_category(categories, num_categories, category);
        category_id = num_categories - 1;
    }
    strcpy(expenses[num_expenses].category, category);
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].date = date;
    num_expenses++;
}

void print_expenses(struct expense* expenses, int num_expenses, struct category* categories, int num_categories) {
    for (int i = 0; i < num_expenses; i++) {
        int category_id = get_category_id(categories, num_categories, expenses[i].category);
        printf("Expense %d:\n", i+1);
        printf("Category: %s\n", categories[category_id].name);
        printf("Description: %s\n", expenses[i].description);
        printf("Amount: $%.2f\n", expenses[i].amount);
        printf("Date: %d\n\n", expenses[i].date);
    }
}

int main() {
    struct expense expenses[MAX_EXPENSES];
    struct category categories[MAX_CATEGORIES];
    int num_expenses = 0;
    int num_categories = 0;

    add_category(categories, num_categories, "Food");
    add_category(categories, num_categories, "Entertainment");
    add_category(categories, num_categories, "Transportation");

    add_expense(expenses, num_expenses, categories, num_categories, "Food", "Groceries", 50.00, 20220101);
    add_expense(expenses, num_expenses, categories, num_categories, "Entertainment", "Movie ticket", 10.50, 20220102);
    add_expense(expenses, num_expenses, categories, num_categories, "Transportation", "Gas", 30.75, 20220103);

    print_expenses(expenses, num_expenses, categories, num_categories);

    return 0;
}