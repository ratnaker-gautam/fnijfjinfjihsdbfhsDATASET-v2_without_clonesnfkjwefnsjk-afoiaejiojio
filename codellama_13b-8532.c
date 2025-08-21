//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: retro
/*
 * A retro-style banking record system in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to represent a customer
typedef struct {
    char name[50];
    char address[100];
    float balance;
} Customer;

// Define a structure to represent a transaction
typedef struct {
    char type[10]; // "deposit" or "withdrawal"
    float amount;
} Transaction;

// Function to print a customer's record
void print_customer_record(Customer cust) {
    printf("Name: %s\n", cust.name);
    printf("Address: %s\n", cust.address);
    printf("Balance: $%.2f\n", cust.balance);
}

// Function to deposit an amount into a customer's account
void deposit(Customer *cust, float amount) {
    cust->balance += amount;
}

// Function to withdraw an amount from a customer's account
void withdraw(Customer *cust, float amount) {
    if (amount > cust->balance) {
        printf("Insufficient funds\n");
        return;
    }
    cust->balance -= amount;
}

// Function to print a transaction
void print_transaction(Transaction trans) {
    printf("Type: %s\n", trans.type);
    printf("Amount: $%.2f\n", trans.amount);
}

// Function to perform a transaction
void perform_transaction(Customer *cust, Transaction trans) {
    if (strcmp(trans.type, "deposit") == 0) {
        deposit(cust, trans.amount);
    } else if (strcmp(trans.type, "withdrawal") == 0) {
        withdraw(cust, trans.amount);
    }
}

// Main function
int main() {
    // Create a customer
    Customer cust;
    strcpy(cust.name, "John Doe");
    strcpy(cust.address, "123 Main St");
    cust.balance = 1000.00;

    // Print the customer's record
    print_customer_record(cust);

    // Perform a deposit transaction
    Transaction trans;
    strcpy(trans.type, "deposit");
    trans.amount = 500.00;
    perform_transaction(&cust, trans);

    // Print the customer's record again
    print_customer_record(cust);

    // Perform a withdrawal transaction
    strcpy(trans.type, "withdrawal");
    trans.amount = 200.00;
    perform_transaction(&cust, trans);

    // Print the customer's record again
    print_customer_record(cust);

    return 0;
}