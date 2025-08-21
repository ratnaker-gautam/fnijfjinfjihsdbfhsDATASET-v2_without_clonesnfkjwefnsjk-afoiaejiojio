//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of expenses
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
    char *description;
    double amount;
    int category;
} expense_t;

// Define the categories of expenses
enum category_t {
    FOOD,
    DRINK,
    ENTERTAINMENT,
    OTHER
};

// Create an array of expenses
expense_t expenses[MAX_EXPENSES];

// Initialize the number of expenses
int num_expenses = 0;

// Get the user input for an expense
void get_expense_input(expense_t *expense) {
    // Get the description of the expense
    printf("Enter the description of the expense: ");
    char *description = malloc(100);
    fgets(description, 100, stdin);
    expense->description = description;

    // Get the amount of the expense
    printf("Enter the amount of the expense: ");
    double amount;
    scanf("%lf", &amount);
    expense->amount = amount;

    // Get the category of the expense
    printf("Enter the category of the expense (1: Food, 2: Drink, 3: Entertainment, 4: Other): ");
    int category;
    scanf("%d", &category);
    expense->category = category;
}

// Add an expense to the array of expenses
void add_expense(expense_t expense) {
    // Check if the array of expenses is full
    if (num_expenses == MAX_EXPENSES) {
        printf("The array of expenses is full.\n");
        return;
    }

    // Add the expense to the array
    expenses[num_expenses] = expense;
    num_expenses++;
}

// Print the array of expenses
void print_expenses() {
    // Print the header of the table
    printf("Description\tAmount\tCategory\n");

    // Print each expense in the table
    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%.2f\t", expenses[i].description, expenses[i].amount);

        // Print the category of the expense
        switch (expenses[i].category) {
            case FOOD:
                printf("Food\n");
                break;
            case DRINK:
                printf("Drink\n");
                break;
            case ENTERTAINMENT:
                printf("Entertainment\n");
                break;
            case OTHER:
                printf("Other\n");
                break;
        }
    }
}

// Calculate the total amount of expenses
double calculate_total_amount() {
    // Initialize the total amount
    double total_amount = 0.0;

    // Calculate the total amount of expenses
    for (int i = 0; i < num_expenses; i++) {
        total_amount += expenses[i].amount;
    }

    // Return the total amount
    return total_amount;
}

// Calculate the average amount of expenses
double calculate_average_amount() {
    // Calculate the total amount of expenses
    double total_amount = calculate_total_amount();

    // Calculate the average amount of expenses
    double average_amount = total_amount / num_expenses;

    // Return the average amount
    return average_amount;
}

// Calculate the standard deviation of the expenses
double calculate_standard_deviation() {
    // Calculate the mean of the expenses
    double mean = calculate_average_amount();

    // Calculate the variance of the expenses
    double variance = 0.0;
    for (int i = 0; i < num_expenses; i++) {
        variance += pow(expenses[i].amount - mean, 2);
    }
    variance /= num_expenses;

    // Calculate the standard deviation of the expenses
    double standard_deviation = sqrt(variance);

    // Return the standard deviation
    return standard_deviation;
}

// Main function
int main() {
    // Get the user input for the expenses
    for (int i = 0; i < num_expenses; i++) {
        get_expense_input(&expenses[i]);
    }

    // Print the array of expenses
    print_expenses();

    // Calculate the total amount of expenses
    double total_amount = calculate_total_amount();

    // Calculate the average amount of expenses
    double average_amount = calculate_average_amount();

    // Calculate the standard deviation of the expenses
    double standard_deviation = calculate_standard_deviation();

    // Print the summary of the expenses
    printf("Total amount: %.2f\n", total_amount);
    printf("Average amount: %.2f\n", average_amount);
    printf("Standard deviation: %.2f\n", standard_deviation);

    return 0;
}