//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 1000
#define MAX_CATEGORIES 50
#define MAX_CATEGORY_NAME_LENGTH 50
#define MAX_EXPENSE_NAME_LENGTH 100

typedef struct {
    char name[MAX_CATEGORY_NAME_LENGTH];
    int total_expenses;
} Category;

typedef struct {
    char name[MAX_EXPENSE_NAME_LENGTH];
    float amount;
    int date;
    char category[MAX_CATEGORY_NAME_LENGTH];
} Expense;

int num_categories = 0;
Category categories[MAX_CATEGORIES];
int num_expenses = 0;
Expense expenses[MAX_EXPENSES];

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].total_expenses = 0;
    num_categories++;
}

int get_category_index(char* name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_expense(char* name, float amount, int date, char* category) {
    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].date = date;
    strcpy(expenses[num_expenses].category, category);
    num_expenses++;
}

int get_expense_index(char* name) {
    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: $%d\n", categories[i].name, categories[i].total_expenses);
    }
}

void print_expenses() {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s: $%.2f (%d)\n", expenses[i].name, expenses[i].amount, expenses[i].date);
    }
}

int main() {
    add_category("Food");
    add_category("Entertainment");
    add_category("Transportation");
    add_category("Housing");
    add_category("Clothing");

    add_expense("Groceries", 50.00, 20220101, "Food");
    add_expense("Restaurant", 25.00, 20220102, "Food");
    add_expense("Movie Tickets", 15.00, 20220103, "Entertainment");
    add_expense("Gas", 40.00, 20220104, "Transportation");
    add_expense("Rent", 1000.00, 20220105, "Housing");
    add_expense("Clothes", 75.00, 20220106, "Clothing");

    print_categories();
    print_expenses();

    return 0;
}