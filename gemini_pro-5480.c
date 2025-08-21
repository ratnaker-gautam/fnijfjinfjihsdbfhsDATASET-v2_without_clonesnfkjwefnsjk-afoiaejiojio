//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses and categories
#define MAX_EXPENSES 100
#define MAX_CATEGORIES 10

// Define the expense structure
typedef struct {
    char description[50];
    float amount;
    char category[20];
    char date[11];
} Expense;

// Define the category structure
typedef struct {
    char name[20];
    float total;
    int count;
} Category;

// Define the global variables
Expense expenses[MAX_EXPENSES];
Category categories[MAX_CATEGORIES];
int num_expenses = 0;
int num_categories = 0;

// Function to add an expense
void add_expense(char *description, float amount, char *category, char *date) {
    // Check if the number of expenses has reached the maximum
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    // Add the expense to the array
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].category, category);
    strcpy(expenses[num_expenses].date, date);

    // Increment the number of expenses
    num_expenses++;
}

// Function to add a category
void add_category(char *name) {
    // Check if the number of categories has reached the maximum
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }

    // Add the category to the array
    strcpy(categories[num_categories].name, name);
    categories[num_categories].total = 0;
    categories[num_categories].count = 0;

    // Increment the number of categories
    num_categories++;
}

// Function to update a category total
void update_category_total(char *category, float amount) {
    // Find the category in the array
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category) == 0) {
            break;
        }
    }

    // Check if the category was found
    if (i == num_categories) {
        printf("Error: Category not found.\n");
        return;
    }

    // Update the category total
    categories[i].total += amount;
    categories[i].count++;
}

// Function to print the expenses
void print_expenses() {
    // Print the header
    printf("Expenses:\n");
    printf("%-5s %-20s %-10s %-10s %-10s\n", "ID", "Description", "Amount", "Category", "Date");

    // Print the expenses
    int i;
    for (i = 0; i < num_expenses; i++) {
        printf("%-5d %-20s %-10.2f %-10s %-10s\n", i + 1, expenses[i].description, expenses[i].amount, expenses[i].category, expenses[i].date);
    }
}

// Function to print the categories
void print_categories() {
    // Print the header
    printf("Categories:\n");
    printf("%-20s %-10s %-10s\n", "Name", "Total", "Count");

    // Print the categories
    int i;
    for (i = 0; i < num_categories; i++) {
        printf("%-20s %-10.2f %-10d\n", categories[i].name, categories[i].total, categories[i].count);
    }
}

// Main function
int main() {
    // Add some sample expenses
    add_expense("Groceries", 100.00, "Food", "2023-01-01");
    add_expense("Gas", 50.00, "Transportation", "2023-01-02");
    add_expense("Rent", 1500.00, "Housing", "2023-01-05");
    add_expense("Utilities", 200.00, "Utilities", "2023-01-07");
    add_expense("Entertainment", 50.00, "Entertainment", "2023-01-10");

    // Add some sample categories
    add_category("Food");
    add_category("Transportation");
    add_category("Housing");
    add_category("Utilities");
    add_category("Entertainment");

    // Update the category totals
    update_category_total("Food", 100.00);
    update_category_total("Transportation", 50.00);
    update_category_total("Housing", 1500.00);
    update_category_total("Utilities", 200.00);
    update_category_total("Entertainment", 50.00);

    // Print the expenses
    print_expenses();

    // Print the categories
    print_categories();

    return 0;
}