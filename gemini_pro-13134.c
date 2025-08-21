//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of transactions in the planner
#define MAX_TRANSACTIONS 100

// Define the structure of a transaction
typedef struct {
    char description[50];    // Description of the transaction
    float amount;           // Amount of the transaction
    int type;                // Type of the transaction (0 for expense, 1 for income)
} Transaction;

// Create the personal finance planner
Transaction transactions[MAX_TRANSACTIONS];
int num_transactions = 0;

// Function to add a transaction to the planner
void add_transaction(char *description, float amount, int type) {
    // Check if the number of transactions has reached the maximum
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: The maximum number of transactions has been reached.\n");
        return;
    }

    // Store the transaction in the planner
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].type = type;

    // Increment the number of transactions
    num_transactions++;
}

// Function to print the transactions in the planner
void print_transactions() {
    // Iterate over the transactions
    for (int i = 0; i < num_transactions; i++) {
        // Print the transaction
        printf("%s: %.2f (%s)\n", transactions[i].description, transactions[i].amount, transactions[i].type == 0 ? "Expense" : "Income");
    }
}

// Function to calculate the total expenses and income in the planner
void calculate_totals(float *total_expenses, float *total_income) {
    // Initialize the total expenses and income to 0
    *total_expenses = 0;
    *total_income = 0;

    // Iterate over the transactions
    for (int i = 0; i < num_transactions; i++) {
        // Add the amount of the transaction to the total expenses or income
        if (transactions[i].type == 0) {
            *total_expenses += transactions[i].amount;
        } else {
            *total_income += transactions[i].amount;
        }
    }
}

// Function to print the totals in the planner
void print_totals(float total_expenses, float total_income) {
    // Print the totals
    printf("Total expenses: %.2f\n", total_expenses);
    printf("Total income: %.2f\n", total_income);
}

// Function to main menu
void main_menu() {
    int choice;

    do {
        // Display the menu
        printf("\nPersonal Finance Planner\n");
        printf("1. Add a transaction\n");
        printf("2. Print transactions\n");
        printf("3. Calculate totals\n");
        printf("4. Print totals\n");
        printf("5. Quit\n");

        // Get the user's choice
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                // Add a transaction
                char description[50];
                float amount;
                int type;

                printf("Enter the description of the transaction: ");
                scanf("%s", description);

                printf("Enter the amount of the transaction: ");
                scanf("%f", &amount);

                printf("Enter the type of the transaction (0 for expense, 1 for income): ");
                scanf("%d", &type);

                add_transaction(description, amount, type);

                break;

            case 2:
                // Print transactions
                print_transactions();

                break;

            case 3:
                // Calculate totals
                float total_expenses;
                float total_income;

                calculate_totals(&total_expenses, &total_income);

                break;

            case 4:
                // Print totals
                print_totals(total_expenses, total_income);

                break;

            case 5:
                // Quit
                printf("Goodbye!\n");

                break;

            default:
                // Invalid choice
                printf("Invalid choice. Please enter a number between 1 and 5.\n");
        }
    } while (choice != 5);
}

// Main function
int main() {
    // Welcome the user
    printf("Welcome to the Personal Finance Planner!\n");

    // Display the main menu
    main_menu();

    return 0;
}