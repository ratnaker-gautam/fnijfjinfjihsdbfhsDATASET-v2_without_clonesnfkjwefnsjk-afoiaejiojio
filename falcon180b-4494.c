//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 50
#define MAX_EXPENSES 100
#define MAX_CATEGORY_NAME_LENGTH 50

typedef struct {
    char name[MAX_CATEGORY_NAME_LENGTH];
    double total;
} Category;

typedef struct {
    char name[MAX_CATEGORY_NAME_LENGTH];
    Category *category;
} Expense;

Category categories[MAX_CATEGORIES];
Expense expenses[MAX_EXPENSES];
int num_categories = 0;
int num_expenses = 0;

void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories. ");
        return;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].total = 0;
    num_categories++;
}

int get_category_index(char *name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_expense(char *category_name, char *name, double amount) {
    int category_index = get_category_index(category_name);
    if (category_index == -1) {
        add_category(category_name);
        category_index = num_categories - 1;
    }
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Too many expenses. ");
        return;
    }
    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].category = &categories[category_index];
    num_expenses++;
}

void print_report(void) {
    printf("Expense Report\n");
    printf("Category\tTotal\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\t%.2f\n", categories[i].name, categories[i].total);
    }
    printf("\n");
}

int main(void) {
    add_category("Food");
    add_category("Entertainment");
    add_expense("Food", "Groceries", 100);
    add_expense("Food", "Dining Out", 50);
    add_expense("Entertainment", "Movies", 20);
    print_report();
    return 0;
}