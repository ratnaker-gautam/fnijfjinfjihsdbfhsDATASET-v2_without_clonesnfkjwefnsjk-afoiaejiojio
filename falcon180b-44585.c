//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_EXPENSES 1000

typedef struct {
    char name[50];
    float amount;
    int category;
} expense;

typedef struct {
    char name[50];
    int num_expenses;
    expense expenses[MAX_EXPENSES];
} category;

category categories[MAX_CATEGORIES];
int num_categories = 0;

int add_category(char* name) {
    category* new_category = &categories[num_categories];
    strcpy(new_category->name, name);
    new_category->num_expenses = 0;
    num_categories++;
    return num_categories - 1;
}

int add_expense(int category_id, char* name, float amount) {
    category* category = &categories[category_id];
    expense* new_expense = &category->expenses[category->num_expenses];
    strcpy(new_expense->name, name);
    new_expense->amount = amount;
    new_expense->category = category_id;
    category->num_expenses++;
    return category_id;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%d. %s\n", i + 1, categories[i].name);
    }
}

void print_expenses(int category_id) {
    category* category = &categories[category_id];
    printf("\nExpenses in %s:\n", category->name);
    for (int i = 0; i < category->num_expenses; i++) {
        expense* expense = &category->expenses[i];
        printf("%d. %s: $%.2f\n", i + 1, expense->name, expense->amount);
    }
}

int main() {
    add_category("Groceries");
    add_category("Entertainment");
    int groceries_id = add_category("Food");
    int entertainment_id = add_category("Movies");
    add_expense(groceries_id, "Milk", 3.50);
    add_expense(groceries_id, "Eggs", 2.00);
    add_expense(entertainment_id, "Avengers", 12.00);
    add_expense(entertainment_id, "Star Wars", 8.50);
    print_categories();
    print_expenses(groceries_id);
    print_expenses(entertainment_id);
    return 0;
}