//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LEN 50
#define MAX_CATEGORY_LEN 50
#define MAX_AMOUNT_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char category[MAX_CATEGORY_LEN];
    char amount[MAX_AMOUNT_LEN];
    bool is_expense;
} item_t;

void add_item(item_t* items, int count, char* name, char* category, char* amount, bool is_expense) {
    if (count >= MAX_ITEMS) {
        fprintf(stderr, "Maximum number of items reached.\n");
        return;
    }

    strncpy(items[count].name, name, MAX_NAME_LEN);
    strncpy(items[count].category, category, MAX_CATEGORY_LEN);
    strncpy(items[count].amount, amount, MAX_AMOUNT_LEN);
    items[count].is_expense = is_expense;

    count++;
}

void display_items(item_t* items, int count) {
    printf("Item\tCategory\tAmount\tExpense/Income\n");

    for (int i = 0; i < count; i++) {
        printf("%s\t%s\t%s\t%s\n", items[i].name, items[i].category, items[i].amount, items[i].is_expense? "Expense" : "Income");
    }
}

void calculate_total(item_t* items, int count, char* category, bool is_expense, double* total) {
    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].category, category) == 0 && items[i].is_expense == is_expense) {
            *total += atof(items[i].amount);
        }
    }
}

int main() {
    item_t items[MAX_ITEMS];
    int count = 0;

    add_item(items, count, "Rent", "Housing", "1000.00", true);
    add_item(items, count, "Groceries", "Food", "200.00", true);
    add_item(items, count, "Salary", "Income", "3000.00", false);
    add_item(items, count, "Electricity Bill", "Utilities", "150.00", true);
    add_item(items, count, "Internet Bill", "Utilities", "75.00", true);
    add_item(items, count, "Shopping", "Clothing", "500.00", true);

    display_items(items, count);

    double total_expenses = 0;
    calculate_total(items, count, "Housing", true, &total_expenses);
    printf("Total expenses on Housing: $%.2f\n", total_expenses);

    double total_income = 0;
    calculate_total(items, count, "Income", false, &total_income);
    printf("Total income: $%.2f\n", total_income);

    return 0;
}