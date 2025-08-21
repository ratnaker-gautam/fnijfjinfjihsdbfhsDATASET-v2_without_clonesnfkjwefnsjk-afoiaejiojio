//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000
#define MAX_CATEGORIES 10

typedef struct {
    char name[MAX_SIZE];
    int count;
    float total;
} Category;

Category categories[MAX_CATEGORIES];
int num_categories = 0;

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].count = 0;
    categories[num_categories].total = 0.0;
    num_categories++;
}

int find_category(char* name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_expense(char* category, char* description, float amount) {
    int category_index = find_category(category);
    if (category_index == -1) {
        add_category(category);
        category_index = num_categories - 1;
    }
    categories[category_index].count++;
    categories[category_index].total += amount;
}

void print_expenses() {
    printf("Expenses:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: %d expenses, $%.2f total\n", categories[i].name, categories[i].count, categories[i].total);
    }
}

int main() {
    add_category("Food");
    add_category("Housing");
    add_category("Transportation");
    add_category("Entertainment");
    add_category("Clothing");
    add_category("Utilities");
    add_category("Health");
    add_category("Education");
    add_category("Personal Care");

    add_expense("Food", "Groceries", 50.00);
    add_expense("Housing", "Rent", 1000.00);
    add_expense("Transportation", "Gas", 25.00);
    add_expense("Entertainment", "Movie Ticket", 12.50);
    add_expense("Clothing", "New Shirt", 30.00);
    add_expense("Utilities", "Electricity", 75.00);
    add_expense("Health", "Doctor's Visit", 100.00);
    add_expense("Education", "Books", 50.00);
    add_expense("Personal Care", "Haircut", 20.00);

    print_expenses();

    return 0;
}