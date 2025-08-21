//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    int total_expenses;
} category;

typedef struct {
    char description[100];
    float amount;
    time_t date;
} expense;

category categories[MAX_CATEGORIES];
expense expenses[MAX_EXPENSES];

int num_categories = 0, num_expenses = 0;

void initialize() {
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        categories[i].total_expenses = 0;
    }
}

void add_category(char* name) {
    if (num_categories < MAX_CATEGORIES) {
        strcpy(categories[num_categories].name, name);
        num_categories++;
    } else {
        printf("Cannot add more than %d categories\n", MAX_CATEGORIES);
    }
}

void add_expense(char* description, float amount, time_t date) {
    if (num_expenses < MAX_EXPENSES) {
        strcpy(expenses[num_expenses].description, description);
        expenses[num_expenses].amount = amount;
        expenses[num_expenses].date = date;
        num_expenses++;
    } else {
        printf("Cannot add more than %d expenses\n", MAX_EXPENSES);
    }
}

void print_categories() {
    for (int i = 0; i < num_categories; i++) {
        printf("%s: $%.2f\n", categories[i].name, categories[i].total_expenses);
    }
}

void print_expenses() {
    for (int i = 0; i < num_expenses; i++) {
        printf("%s - $%.2f - %s\n", expenses[i].description, expenses[i].amount, ctime(&expenses[i].date));
    }
}

int main() {
    initialize();

    add_category("Food");
    add_category("Transportation");
    add_category("Entertainment");

    add_expense("Groceries", 50.00, time(NULL));
    add_expense("Gas", 25.00, time(NULL));
    add_expense("Movie Tickets", 10.00, time(NULL));

    print_categories();
    print_expenses();

    return 0;
}