//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_EXPENSES 1000
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
    int category;
} expense;

expense expenses[MAX_EXPENSES];
char categories[MAX_CATEGORIES][MAX_NAME_LENGTH];
int num_categories = 0;
int num_expenses = 0;

void add_category(char* name) {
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

void add_expense(char* name, float amount, int category) {
    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].category = category;
    num_expenses++;
}

void print_expenses_by_category(int category_index) {
    printf("Expenses in category '%s':\n", categories[category_index]);
    for (int i = 0; i < num_expenses; i++) {
        if (expenses[i].category == category_index) {
            printf("%s: $%.2f\n", expenses[i].name, expenses[i].amount);
        }
    }
}

void print_all_expenses() {
    printf("All expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s: $%.2f (category: %d)\n", expenses[i].name, expenses[i].amount, expenses[i].category);
    }
}

int main() {
    add_category("Food");
    add_category("Entertainment");
    add_category("Transportation");

    add_expense("Groceries", 100.50, 0);
    add_expense("Movie ticket", 12.00, 1);
    add_expense("Gas", 35.75, 2);

    print_all_expenses();

    print_expenses_by_category(0);
    print_expenses_by_category(1);
    print_expenses_by_category(2);

    return 0;
}