//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses and categories
#define MAX_EXPENSES 100
#define MAX_CATEGORIES 10

// Define the structure of an expense
typedef struct {
    char description[50];
    float amount;
    char category[20];
} expense_t;

// Define the structure of a category
typedef struct {
    char name[20];
    float total;
} category_t;

// Define the array of expenses
expense_t expenses[MAX_EXPENSES];

// Define the array of categories
category_t categories[MAX_CATEGORIES];

// Define the number of expenses
int num_expenses = 0;

// Define the number of categories
int num_categories = 0;

// Function to add an expense
void add_expense(char *description, float amount, char *category) {
    // Check if the number of expenses has reached the maximum
    if (num_expenses == MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    // Copy the description, amount, and category to the expense array
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].category, category);

    // Increment the number of expenses
    num_expenses++;
}

// Function to add a category
void add_category(char *name) {
    // Check if the number of categories has reached the maximum
    if (num_categories == MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }

    // Copy the name to the category array
    strcpy(categories[num_categories].name, name);

    // Set the total to 0
    categories[num_categories].total = 0;

    // Increment the number of categories
    num_categories++;
}

// Function to print the expenses
void print_expenses() {
    // Print the header
    printf("Expenses:\n");
    printf("Description\tAmount\tCategory\n");

    // Loop through the expenses and print them
    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%.2f\t%s\n", expenses[i].description, expenses[i].amount, expenses[i].category);
    }
}

// Function to print the categories
void print_categories() {
    // Print the header
    printf("Categories:\n");
    printf("Name\tTotal\n");

    // Loop through the categories and print them
    for (int i = 0; i < num_categories; i++) {
        printf("%s\t%.2f\n", categories[i].name, categories[i].total);
    }
}

// Function to calculate the total expenses
float calculate_total_expenses() {
    // Initialize the total to 0
    float total = 0;

    // Loop through the expenses and add the amounts to the total
    for (int i = 0; i < num_expenses; i++) {
        total += expenses[i].amount;
    }

    // Return the total
    return total;
}

// Function to calculate the total expenses for a category
float calculate_category_total(char *category) {
    // Initialize the total to 0
    float total = 0;

    // Loop through the expenses and add the amounts to the total if the category matches
    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].category, category) == 0) {
            total += expenses[i].amount;
        }
    }

    // Return the total
    return total;
}

// Function to get the category of an expense
char *get_category(char *description) {
    // Loop through the expenses and return the category if the description matches
    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].description, description) == 0) {
            return expenses[i].category;
        }
    }

    // Return NULL if the description is not found
    return NULL;
}

// Main function
int main() {
    // Add some sample expenses
    add_expense("Groceries", 100.00, "Food");
    add_expense("Gas", 50.00, "Transportation");
    add_expense("Rent", 1200.00, "Housing");
    add_expense("Utilities", 200.00, "Utilities");
    add_expense("Entertainment", 100.00, "Entertainment");

    // Add some sample categories
    add_category("Food");
    add_category("Transportation");
    add_category("Housing");
    add_category("Utilities");
    add_category("Entertainment");

    // Print the expenses
    print_expenses();

    // Print the categories
    print_categories();

    // Calculate the total expenses
    float total_expenses = calculate_total_expenses();

    // Print the total expenses
    printf("Total expenses: %.2f\n", total_expenses);

    // Calculate the total expenses for a category
    float category_total = calculate_category_total("Food");

    // Print the category total
    printf("Total expenses for Food: %.2f\n", category_total);

    // Get the category of an expense
    char *category = get_category("Gas");

    // Print the category
    printf("Category of Gas: %s\n", category);

    return 0;
}