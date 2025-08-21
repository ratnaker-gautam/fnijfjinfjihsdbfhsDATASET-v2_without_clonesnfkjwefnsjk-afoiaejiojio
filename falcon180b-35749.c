//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_EXPENSES 1000

typedef struct {
    char name[50];
    int expenses[MAX_EXPENSES];
} Category;

typedef struct {
    char name[50];
    int amount;
    char category[50];
} Expense;

Category categories[MAX_CATEGORIES];
Expense expenses[MAX_EXPENSES];

int num_categories = 0, num_expenses = 0;

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    num_categories++;
}

void add_expense(char* name, int amount, char* category) {
    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].category, category);
    num_expenses++;
}

void print_categories() {
    printf("Categories:\n");
    for(int i=0; i<num_categories; i++) {
        printf("%s\n", categories[i].name);
    }
}

void print_expenses(char* category) {
    printf("Expenses in %s:\n", category);
    for(int i=0; i<num_expenses; i++) {
        if(strcmp(expenses[i].category, category) == 0) {
            printf("%s: $%d\n", expenses[i].name, expenses[i].amount);
        }
    }
}

int main() {
    add_category("Food");
    add_category("Clothing");
    add_category("Entertainment");

    add_expense("Groceries", 100, "Food");
    add_expense("Restaurant", 50, "Food");
    add_expense("Shirt", 30, "Clothing");
    add_expense("Movie", 10, "Entertainment");

    print_categories();

    print_expenses("Food");
    print_expenses("Clothing");
    print_expenses("Entertainment");

    return 0;
}