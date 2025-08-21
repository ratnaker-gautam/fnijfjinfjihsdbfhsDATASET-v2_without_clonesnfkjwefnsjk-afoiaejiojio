//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
    char description[50];
    float amount;
    char category[20];
    char date[11];
} expense;

// Define the array of expenses
expense expenses[MAX_EXPENSES];

// Define the number of expenses
int num_expenses = 0;

// Function to add an expense
void add_expense(char *description, float amount, char *category, char *date) {
    // Check if the array of expenses is full
    if (num_expenses == MAX_EXPENSES) {
        printf("Error: The array of expenses is full.\n");
        return;
    }
    
    // Copy the description, amount, category, and date into the array of expenses
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].category, category);
    strcpy(expenses[num_expenses].date, date);
        
    // Increment the number of expenses
    num_expenses++;
}

// Function to print the expenses
void print_expenses() {
    // Print the header
    printf("Description\tAmount\tCategory\tDate\n");

    // Print each expense
    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%.2f\t%s\t%s\n", expenses[i].description, expenses[i].amount, expenses[i].category, expenses[i].date);
    }
}

// Function to get the total amount of expenses
float get_total_amount() {
    float total_amount = 0;

    // Add the amount of each expense to the total amount
    for (int i = 0; i < num_expenses; i++) {
        total_amount += expenses[i].amount;
    }

    // Return the total amount
    return total_amount;
}

// Function to get the average amount of expenses
float get_average_amount() {
    // Get the total amount of expenses
    float total_amount = get_total_amount();

    // Return the average amount of expenses
    return total_amount / num_expenses;
}

// Function to get the maximum amount of expenses
float get_maximum_amount() {
    // Set the maximum amount to the amount of the first expense
    float max_amount = expenses[0].amount;

    // Find the maximum amount of expenses
    for (int i = 1; i < num_expenses; i++) {
        if (expenses[i].amount > max_amount) {
            max_amount = expenses[i].amount;
        }
    }

    // Return the maximum amount of expenses
    return max_amount;
}

// Function to get the minimum amount of expenses
float get_minimum_amount() {
    // Set the minimum amount to the amount of the first expense
    float min_amount = expenses[0].amount;

    // Find the minimum amount of expenses
    for (int i = 1; i < num_expenses; i++) {
        if (expenses[i].amount < min_amount) {
            min_amount = expenses[i].amount;
        }
    }

    // Return the minimum amount of expenses
    return min_amount;
}

// Function to get the most expensive category
char *get_most_expensive_category() {
    // Set the most expensive category to the category of the first expense
    char *most_expensive_category = expenses[0].category;

    // Find the most expensive category
    for (int i = 1; i < num_expenses; i++) {
        if (expenses[i].amount > expenses[i - 1].amount) {
            most_expensive_category = expenses[i].category;
        }
    }

    // Return the most expensive category
    return most_expensive_category;
}

// Function to get the least expensive category
char *get_least_expensive_category() {
    // Set the least expensive category to the category of the first expense
    char *least_expensive_category = expenses[0].category;

    // Find the least expensive category
    for (int i = 1; i < num_expenses; i++) {
        if (expenses[i].amount < expenses[i - 1].amount) {
            least_expensive_category = expenses[i].category;
        }
    }

    // Return the least expensive category
    return least_expensive_category;
}

// Main function
int main() {
    // Add some expenses
    add_expense("Groceries", 100.00, "Food", "2023-01-01");
    add_expense("Rent", 1200.00, "Housing", "2023-01-01");
    add_expense("Utilities", 200.00, "Housing", "2023-01-01");
    add_expense("Transportation", 300.00, "Transportation", "2023-01-01");
    add_expense("Entertainment", 100.00, "Entertainment", "2023-01-01");

    // Print the expenses
    print_expenses();

    // Get the total amount of expenses
    float total_amount = get_total_amount();

    // Get the average amount of expenses
    float average_amount = get_average_amount();
    
    // Get the maximum amount of expenses
    float maximum_amount = get_maximum_amount();
    
    // Get the minimum amount of expenses
    float minimum_amount = get_minimum_amount();
    
    // Get the most expensive category
    char *most_expensive_category = get_most_expensive_category();
    
    // Get the least expensive category
    char *least_expensive_category = get_least_expensive_category();

    // Print the total amount of expenses
    printf("Total amount: %.2f\n", total_amount);
    
    // Print the average amount of expenses
    printf("Average amount: %.2f\n", average_amount);
    
    // Print the maximum amount of expenses
    printf("Maximum amount: %.2f\n", maximum_amount);
    
    // Print the minimum amount of expenses
    printf("Minimum amount: %.2f\n", minimum_amount);
    
    // Print the most expensive category
    printf("Most expensive category: %s\n", most_expensive_category);
    
    // Print the least expensive category
    printf("Least expensive category: %s\n", least_expensive_category);

    return 0;
}