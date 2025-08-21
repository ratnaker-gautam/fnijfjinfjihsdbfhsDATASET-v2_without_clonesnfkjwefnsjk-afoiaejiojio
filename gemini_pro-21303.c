//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: complete
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of transactions
#define MAX_TRANSACTIONS 100

// Define the structure of a transaction
typedef struct {
    char description[50];
    float amount;
    int type; // 0 for income, 1 for expense
} transaction_t;

// Function to print the menu
void print_menu() {
    printf("Personal Finance Planner\n");
    printf("-------------------------\n");
    printf("1. Add a transaction\n");
    printf("2. View transactions\n");
    printf("3. Calculate total income and expenses\n");
    printf("4. Exit\n");
}

// Function to get the user's choice
int get_choice() {
    int choice;
    printf("Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}

// Function to add a transaction
void add_transaction(transaction_t *transactions, int *num_transactions) {
    // Get the transaction details from the user
    printf("Enter the transaction description: ");
    scanf("%s", transactions[*num_transactions].description);
    printf("Enter the transaction amount: ");
    scanf("%f", &transactions[*num_transactions].amount);
    printf("Enter the transaction type (0 for income, 1 for expense): ");
    scanf("%d", &transactions[*num_transactions].type);

    // Increment the number of transactions
    (*num_transactions)++;
}

// Function to view transactions
void view_transactions(transaction_t *transactions, int num_transactions) {
    // Print the header
    printf("-------------------------------------------------------\n");
    printf("| Description | Amount | Type |\n");
    printf("-------------------------------------------------------\n");

    // Print each transaction
    for (int i = 0; i < num_transactions; i++) {
        printf("| %s | %.2f | ", transactions[i].description, transactions[i].amount);
        if (transactions[i].type == 0) {
            printf("Income |\n");
        } else {
            printf("Expense |\n");
        }
    }

    // Print the footer
    printf("-------------------------------------------------------\n");
}

// Function to calculate total income and expenses
void calculate_totals(transaction_t *transactions, int num_transactions, float *total_income, float *total_expenses) {
    // Initialize the totals to zero
    *total_income = 0;
    *total_expenses = 0;

    // Calculate the totals
    for (int i = 0; i < num_transactions; i++) {
        if (transactions[i].type == 0) {
            *total_income += transactions[i].amount;
        } else {
            *total_expenses += transactions[i].amount;
        }
    }
}

// Main function
int main() {
    // Create an array of transactions
    transaction_t transactions[MAX_TRANSACTIONS];

    // Initialize the number of transactions to zero
    int num_transactions = 0;

    // Loop until the user exits
    int choice;
    do {
        // Print the menu
        print_menu();

        // Get the user's choice
        choice = get_choice();

        // Process the user's choice
        switch (choice) {
            case 1:
                // Add a transaction
                add_transaction(transactions, &num_transactions);
                break;
            case 2:
                // View transactions
                view_transactions(transactions, num_transactions);
                break;
            case 3:
                // Calculate total income and expenses
                float total_income, total_expenses;
                calculate_totals(transactions, num_transactions, &total_income, &total_expenses);
                printf("Total income: %.2f\n", total_income);
                printf("Total expenses: %.2f\n", total_expenses);
                break;
            case 4:
                // Exit
                break;
            default:
                // Invalid choice
                printf("Invalid choice. Please enter a number between 1 and 4.\n");
        }
    } while (choice != 4);

    return 0;
}