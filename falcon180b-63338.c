//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 50
#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    float total_expenses;
} Category;

typedef struct {
    char name[50];
    char category[50];
    float amount;
} Expense;

int num_categories = 0;
Category categories[MAX_CATEGORIES];

int num_expenses = 0;
Expense expenses[MAX_EXPENSES];

int add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return -1;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].total_expenses = 0.0;
    num_categories++;
    return 0;
}

int add_expense(char* name, char* category, float amount) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Too many expenses.\n");
        return -1;
    }
    strcpy(expenses[num_expenses].name, name);
    strcpy(expenses[num_expenses].category, category);
    expenses[num_expenses].amount = amount;
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(expenses[num_expenses].category, categories[i].name) == 0) {
            categories[i].total_expenses += expenses[num_expenses].amount;
            break;
        }
    }
    num_expenses++;
    return 0;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: $%.2f\n", categories[i].name, categories[i].total_expenses);
    }
}

void print_expenses(char* category) {
    printf("Expenses in %s:\n", category);
    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].category, category) == 0) {
            printf("%s: $%.2f\n", expenses[i].name, expenses[i].amount);
        }
    }
}

int main() {
    add_category("Food");
    add_category("Entertainment");
    add_category("Transportation");
    add_expense("Groceries", "Food", 50.00);
    add_expense("Movie tickets", "Entertainment", 20.00);
    add_expense("Gas", "Transportation", 30.00);
    print_categories();
    print_expenses("Food");
    print_expenses("Entertainment");
    return 0;
}