//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 100
#define MAX_EXPENSES 1000
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int amount;
    char category[MAX_NAME_LENGTH];
} expense;

expense expenses[MAX_EXPENSES];
int num_expenses = 0;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_expenses;
} category;

category categories[MAX_CATEGORIES];
int num_categories = 0;

void add_category(char* name) {
    categories[num_categories].name[0] = '\0';
    strcat(categories[num_categories].name, name);
    num_categories++;
}

void add_expense(char* name, int amount, char* category) {
    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].category, category);
    num_expenses++;
}

void print_expenses() {
    for (int i = 0; i < num_expenses; i++) {
        printf("Name: %s\n", expenses[i].name);
        printf("Amount: $%d\n", expenses[i].amount);
        printf("Category: %s\n\n", expenses[i].category);
    }
}

void print_categories() {
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i].name);
    }
}

int main() {
    add_category("Food");
    add_category("Entertainment");
    add_category("Clothing");

    add_expense("Groceries", 100, "Food");
    add_expense("Movie Tickets", 25, "Entertainment");
    add_expense("New Shoes", 75, "Clothing");

    print_categories();
    print_expenses();

    return 0;
}