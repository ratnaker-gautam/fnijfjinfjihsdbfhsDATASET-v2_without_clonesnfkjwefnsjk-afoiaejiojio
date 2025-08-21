//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_EXPENSES 1000
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    double amount;
    char category[MAX_NAME_LENGTH];
} expense;

int num_categories = 0;
char categories[MAX_CATEGORIES][MAX_NAME_LENGTH];
int num_expenses = 0;
expense expenses[MAX_EXPENSES];

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }
    strcpy(categories[num_categories], name);
    num_categories++;
}

int get_category_index(char* name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_expense(char* name, double amount, char* category) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Too many expenses.\n");
        return;
    }
    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    int category_index = get_category_index(category);
    if (category_index == -1) {
        add_category(category);
        category_index = num_categories - 1;
    }
    strcpy(expenses[num_expenses].category, categories[category_index]);
    num_expenses++;
}

void print_expenses() {
    printf("Category\tExpense\tAmount\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%s\t%.2f\n", expenses[i].category, expenses[i].name, expenses[i].amount);
    }
}

int main() {
    add_category("Food");
    add_category("Transportation");
    add_category("Entertainment");
    add_expense("Groceries", 50.00, "Food");
    add_expense("Gas", 25.00, "Transportation");
    add_expense("Movie Tickets", 10.00, "Entertainment");
    print_expenses();
    return 0;
}