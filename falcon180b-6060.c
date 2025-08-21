//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_EXPENSES 1000

typedef struct {
    char name[50];
    float amount;
    int category;
} Expense;

typedef struct {
    char name[50];
    int count;
} Category;

Category categories[MAX_CATEGORIES];
Expense expenses[MAX_EXPENSES];
int num_categories = 0, num_expenses = 0;

void add_category(char *name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].count = 0;
    num_categories++;
}

int find_category(char *name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_expense(char *name, float amount, int category) {
    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].category = category;
    num_expenses++;
}

int main() {
    add_category("Food");
    add_category("Transportation");
    add_category("Entertainment");

    add_expense("Lunch", 10.50, 0);
    add_expense("Gas", 25.00, 1);
    add_expense("Movie ticket", 12.00, 2);

    printf("Expenses by category:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: $%.2f\n", categories[i].name, 0);
    }

    printf("\nTotal expenses: $%.2f\n", 0);

    for (int i = 0; i < num_expenses; i++) {
        int category = find_category(expenses[i].name);
        if (category >= 0) {
            categories[category].count++;
            expenses[i].category = category;
        } else {
            add_category(expenses[i].name);
            categories[num_categories - 1].count++;
            expenses[i].category = num_categories - 1;
        }
    }

    printf("\nExpenses by category:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: $%.2f\n", categories[i].name, categories[i].count * expenses[0].amount);
    }

    printf("\nTotal expenses: $%.2f\n", expenses[0].amount * num_expenses);

    return 0;
}