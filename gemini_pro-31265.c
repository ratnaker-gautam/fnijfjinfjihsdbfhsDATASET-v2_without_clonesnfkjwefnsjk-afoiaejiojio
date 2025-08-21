//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: retro
// ----------------------------------------------------------------
// BANKING RECORD SYSTEM
// ----------------------------------------------------------------

// Include necessary header files
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of customers
#define MAX_CUSTOMERS 10

// Define the data structure for a customer
struct customer {
    char name[50];
    int account_number;
    double balance;
};

// Declare an array of customers
struct customer customers[MAX_CUSTOMERS];

// Declare the current number of customers
int num_customers = 0;

// Function to add a new customer
void add_customer(char *name, int account_number, double balance) {
    // Check if the array is full
    if (num_customers == MAX_CUSTOMERS) {
        printf("Error: The array is full.\n");
        return;
    }

    // Add the new customer to the array
    strcpy(customers[num_customers].name, name);
    customers[num_customers].account_number = account_number;
    customers[num_customers].balance = balance;

    // Increment the number of customers
    num_customers++;
}

// Function to deposit money into an account
void deposit_money(int account_number, double amount) {
    // Find the customer with the specified account number
    int i;
    for (i = 0; i < num_customers; i++) {
        if (customers[i].account_number == account_number) {
            break;
        }
    }

    // Check if the customer was found
    if (i == num_customers) {
        printf("Error: Customer not found.\n");
        return;
    }

    // Deposit the money into the customer's account
    customers[i].balance += amount;
}

// Function to withdraw money from an account
void withdraw_money(int account_number, double amount) {
    // Find the customer with the specified account number
    int i;
    for (i = 0; i < num_customers; i++) {
        if (customers[i].account_number == account_number) {
            break;
        }
    }

    // Check if the customer was found
    if (i == num_customers) {
        printf("Error: Customer not found.\n");
        return;
    }

    // Withdraw the money from the customer's account
    customers[i].balance -= amount;
}

// Function to print the balance of an account
void print_balance(int account_number) {
    // Find the customer with the specified account number
    int i;
    for (i = 0; i < num_customers; i++) {
        if (customers[i].account_number == account_number) {
            break;
        }
    }

    // Check if the customer was found
    if (i == num_customers) {
        printf("Error: Customer not found.\n");
        return;
    }

    // Print the customer's balance
    printf("Balance: $%.2f\n", customers[i].balance);
}

// Function to print the list of customers
void print_customers() {
    int i;
    for (i = 0; i < num_customers; i++) {
        printf("%s: %d\n", customers[i].name, customers[i].account_number);
    }
}

// Function to get the customer's name
char *get_customer_name(int account_number) {
    // Find the customer with the specified account number
    int i;
    for (i = 0; i < num_customers; i++) {
        if (customers[i].account_number == account_number) {
            break;
        }
    }

    // Check if the customer was found
    if (i == num_customers) {
        return NULL;
    }

    // Return the customer's name
    return customers[i].name;
}

// Main function
int main() {
    // Add some sample customers
    add_customer("John Smith", 123456, 1000.00);
    add_customer("Jane Doe", 654321, 2000.00);
    add_customer("Michael Jones", 789012, 3000.00);

    // Print the list of customers
    printf("Customers:\n");
    print_customers();

    // Get the account number from the user
    int account_number;
    printf("Enter account number: ");
    scanf("%d", &account_number);

    // Get the transaction type from the user
    int transaction_type;
    printf("Enter transaction type (1 = deposit, 2 = withdraw, 3 = balance): ");
    scanf("%d", &transaction_type);

    // Perform the transaction
    switch (transaction_type) {
        case 1:
            // Get the amount to deposit
            double amount;
            printf("Enter amount to deposit: ");
            scanf("%lf", &amount);

            deposit_money(account_number, amount);
            break;
        case 2:
            // Get the amount to withdraw
            printf("Enter amount to withdraw: ");
            scanf("%lf", &amount);

            withdraw_money(account_number, amount);
            break;
        case 3:
            // Print the balance
            print_balance(account_number);
            break;
        default:
            printf("Invalid transaction type.\n");
    }

    // Print the customer's name and new balance
    char *name = get_customer_name(account_number);
    printf("%s: $%.2f\n", name, customers[0].balance);

    return 0;
}