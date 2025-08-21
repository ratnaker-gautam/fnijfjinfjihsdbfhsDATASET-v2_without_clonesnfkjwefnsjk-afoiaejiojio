//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: relaxed
// Banking Record System in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a customer
typedef struct {
    char name[50];
    int account_number;
    float balance;
} Customer;

// Define the structure of a transaction
typedef struct {
    int account_number;
    char transaction_type[50];
    float amount;
} Transaction;

// Function to print a customer's information
void print_customer(Customer *customer) {
    printf("Customer Name: %s\n", customer->name);
    printf("Account Number: %d\n", customer->account_number);
    printf("Balance: %.2f\n", customer->balance);
}

// Function to perform a transaction
void perform_transaction(Transaction *transaction, Customer *customer) {
    if (strcmp(transaction->transaction_type, "deposit") == 0) {
        customer->balance += transaction->amount;
    } else if (strcmp(transaction->transaction_type, "withdraw") == 0) {
        customer->balance -= transaction->amount;
    }
}

// Main function
int main() {
    // Create a customer
    Customer customer = {"John Doe", 12345, 1000.00};

    // Create a transaction
    Transaction transaction = {12345, "deposit", 500.00};

    // Print the customer's information
    print_customer(&customer);

    // Perform the transaction
    perform_transaction(&transaction, &customer);

    // Print the updated customer's information
    print_customer(&customer);

    return 0;
}