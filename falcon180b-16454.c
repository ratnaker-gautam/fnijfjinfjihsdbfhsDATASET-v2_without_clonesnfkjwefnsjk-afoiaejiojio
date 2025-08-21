//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_DATE_LENGTH 20

typedef struct {
    char category[MAX_CATEGORIES];
    char item[MAX_ITEMS];
    char description[MAX_DESCRIPTION_LENGTH];
    char date[MAX_DATE_LENGTH];
    float amount;
} expense;

int num_categories = 0;
char categories[MAX_CATEGORIES][MAX_DESCRIPTION_LENGTH];

int num_items = 0;
expense expenses[MAX_ITEMS];

void add_category(char* category) {
    strcpy(categories[num_categories], category);
    num_categories++;
}

void add_expense(char* category, char* item, char* description, char* date, float amount) {
    strcpy(expenses[num_items].category, category);
    strcpy(expenses[num_items].item, item);
    strcpy(expenses[num_items].description, description);
    strcpy(expenses[num_items].date, date);
    expenses[num_items].amount = amount;
    num_items++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i]);
    }
}

void print_expenses() {
    printf("Expenses:\n");
    for (int i = 0; i < num_items; i++) {
        printf("Category: %s\nItem: %s\nDescription: %s\nDate: %s\nAmount: $%.2f\n\n", expenses[i].category, expenses[i].item, expenses[i].description, expenses[i].date, expenses[i].amount);
    }
}

int main() {
    add_category("Groceries");
    add_category("Entertainment");
    add_category("Transportation");

    add_expense("Groceries", "Milk", "For cereal", "2022-01-01", 3.50);
    add_expense("Groceries", "Eggs", "For breakfast", "2022-01-03", 2.50);
    add_expense("Entertainment", "Movie Tickets", "Saw Spiderman", "2022-01-05", 15.00);
    add_expense("Transportation", "Gas", "Filled up the car", "2022-01-07", 40.00);

    print_categories();
    print_expenses();

    return 0;
}