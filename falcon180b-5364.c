//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100

typedef struct {
    char name[50];
    double amount;
} category;

typedef struct {
    char name[50];
    double price;
} item;

category categories[MAX_CATEGORIES];
item items[MAX_ITEMS];

int num_categories = 0;
int num_items = 0;

void add_category(char* name, double amount) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].amount = amount;
    num_categories++;
}

void add_item(char* name, double price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    strcpy(items[num_items].name, name);
    items[num_items].price = price;
    num_items++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: $%.2f\n", categories[i].name, categories[i].amount);
    }
}

void print_items() {
    printf("\nItems:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: $%.2f\n", items[i].name, items[i].price);
    }
}

void calculate_totals() {
    double total_income = 0;
    double total_expenses = 0;

    for (int i = 0; i < num_categories; i++) {
        total_income += categories[i].amount;
    }

    for (int i = 0; i < num_items; i++) {
        total_expenses += items[i].price;
    }

    printf("\nTotal Income: $%.2f\n", total_income);
    printf("Total Expenses: $%.2f\n", total_expenses);
    printf("Net Income: $%.2f\n", total_income - total_expenses);
}

int main() {
    add_category("Salary", 3000);
    add_category("Side Hustle", 500);
    add_item("Rent", 1000);
    add_item("Groceries", 200);
    add_item("Entertainment", 100);

    print_categories();
    print_items();

    calculate_totals();

    return 0;
}