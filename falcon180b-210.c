//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EXPENSES 100
#define MAX_CATEGORIES 50

typedef struct {
    char name[50];
    int id;
} Category;

typedef struct {
    char description[100];
    float amount;
    int category_id;
} Expense;

Category categories[MAX_CATEGORIES];
Expense expenses[MAX_EXPENSES];
int num_categories = 0;
int num_expenses = 0;

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].id = num_categories;
    num_categories++;
}

int get_category_id(char* name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return categories[i].id;
        }
    }
    add_category(name);
    return num_categories - 1;
}

void add_expense(char* description, float amount, int category_id) {
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].category_id = category_id;
    num_expenses++;
}

void print_expenses() {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s - $%.2f - %s\n", expenses[i].description, expenses[i].amount, categories[expenses[i].category_id].name);
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s - ID: %d\n", categories[i].name, categories[i].id);
    }
}

int main() {
    add_category("Food");
    add_category("Transportation");
    add_category("Entertainment");

    add_expense("Groceries", 50.00, 0);
    add_expense("Gas", 25.00, 1);
    add_expense("Movie Ticket", 10.00, 2);

    print_categories();
    print_expenses();

    return 0;
}