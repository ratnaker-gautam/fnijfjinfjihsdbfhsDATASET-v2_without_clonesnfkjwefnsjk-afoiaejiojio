//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_EXPENSES 100
#define MAX_CATEGORIES 10
#define MAX_CATEGORY_NAME_LENGTH 50
#define MAX_EXPENSE_NAME_LENGTH 100
#define MAX_DATE_LENGTH 20

typedef struct {
    char name[MAX_EXPENSE_NAME_LENGTH];
    char category[MAX_CATEGORY_NAME_LENGTH];
    time_t date;
    float amount;
} expense;

typedef struct {
    char name[MAX_CATEGORY_NAME_LENGTH];
    int num_expenses;
    float total_amount;
} category;

expense expenses[MAX_EXPENSES];
category categories[MAX_CATEGORIES];
int num_expenses = 0;
int num_categories = 0;

void init() {
    memset(expenses, 0, sizeof(expenses));
    memset(categories, 0, sizeof(categories));
    num_expenses = 0;
    num_categories = 0;
}

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }

    strncpy(categories[num_categories].name, name, MAX_CATEGORY_NAME_LENGTH);
    categories[num_categories].num_expenses = 0;
    categories[num_categories].total_amount = 0;

    num_categories++;
}

int get_category_index(char* name) {
    int i;

    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void add_expense(char* name, char* category, float amount) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Too many expenses.\n");
        return;
    }

    int category_index = get_category_index(category);

    if (category_index == -1) {
        add_category(category);
        category_index = num_categories - 1;
    }

    strncpy(expenses[num_expenses].name, name, MAX_EXPENSE_NAME_LENGTH);
    strncpy(expenses[num_expenses].category, category, MAX_CATEGORY_NAME_LENGTH);
    expenses[num_expenses].date = time(NULL);
    expenses[num_expenses].amount = amount;

    categories[category_index].num_expenses++;
    categories[category_index].total_amount += amount;

    num_expenses++;
}

void print_expenses() {
    printf("Name\tCategory\tDate\tAmount\n");

    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%s\t%s\t%.2f\n", expenses[i].name, expenses[i].category, ctime(&expenses[i].date), expenses[i].amount);
    }
}

void print_categories() {
    printf("Name\tNum Expenses\tTotal Amount\n");

    for (int i = 0; i < num_categories; i++) {
        printf("%s\t%d\t%.2f\n", categories[i].name, categories[i].num_expenses, categories[i].total_amount);
    }
}

int main() {
    init();

    add_category("Food");
    add_category("Transportation");

    add_expense("Groceries", "Food", 50.00);
    add_expense("Gas", "Transportation", 25.00);

    print_categories();
    print_expenses();

    return 0;
}