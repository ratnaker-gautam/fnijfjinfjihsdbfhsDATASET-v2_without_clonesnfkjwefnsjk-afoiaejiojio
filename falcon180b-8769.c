//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CATEGORIES 50
#define MAX_EXPENSES 1000

typedef struct {
    char name[50];
    int count;
    float total;
} Category;

typedef struct {
    char description[100];
    int category;
    time_t date;
    float amount;
} Expense;

Category categories[MAX_CATEGORIES];
int num_categories = 0;

Expense expenses[MAX_EXPENSES];
int num_expenses = 0;

void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        exit(1);
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].count = 0;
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

void add_expense(char *description, int category, float amount) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Too many expenses.\n");
        exit(1);
    }
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].category = category;
    expenses[num_expenses].date = time(NULL);
    expenses[num_expenses].amount = amount;
    num_expenses++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s (%d expenses, $%.2f)\n", categories[i].name, categories[i].count, categories[i].total);
    }
}

void print_expenses(int category) {
    if (category == -1) {
        for (int i = 0; i < num_expenses; i++) {
            printf("%s - $%.2f (%s)\n", expenses[i].description, expenses[i].amount, ctime(&expenses[i].date));
        }
    } else {
        int index = get_category_index(categories[category].name);
        if (index == -1) {
            printf("Error: Invalid category.\n");
        } else {
            printf("Expenses in %s:\n", categories[index].name);
            for (int i = 0; i < num_expenses; i++) {
                if (expenses[i].category == index) {
                    printf("%s - $%.2f (%s)\n", expenses[i].description, expenses[i].amount, ctime(&expenses[i].date));
                }
            }
        }
    }
}

void main() {
    add_category("Food");
    add_category("Entertainment");
    add_category("Transportation");

    add_expense("Groceries", 0, 50.00);
    add_expense("Dinner with friends", 0, 30.00);
    add_expense("Movie ticket", 1, 10.00);
    add_expense("Gas", 2, 40.00);

    print_categories();

    print_expenses(0);
    print_expenses(1);
    print_expenses(2);
}