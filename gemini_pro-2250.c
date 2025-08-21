//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct customer {
    char name[50];
    char account_number[20];
    double balance;
};

struct transaction {
    char account_number[20];
    char type[20];
    double amount;
    char date[20];
};

void create_customer(struct customer *customer, char *name, char *account_number, double balance) {
    strcpy(customer->name, name);
    strcpy(customer->account_number, account_number);
    customer->balance = balance;
}

void create_transaction(struct transaction *transaction, char *account_number, char *type, double amount, char *date) {
    strcpy(transaction->account_number, account_number);
    strcpy(transaction->type, type);
    transaction->amount = amount;
    strcpy(transaction->date, date);
}

void print_customer(struct customer *customer) {
    printf("Name: %s\n", customer->name);
    printf("Account Number: %s\n", customer->account_number);
    printf("Balance: %.2f\n", customer->balance);
}

void print_transaction(struct transaction *transaction) {
    printf("Account Number: %s\n", transaction->account_number);
    printf("Type: %s\n", transaction->type);
    printf("Amount: %.2f\n", transaction->amount);
    printf("Date: %s\n", transaction->date);
}

int main() {
    // Create a customer.
    struct customer customer;
    create_customer(&customer, "John Doe", "1234567890", 1000.00);

    // Create a transaction.
    struct transaction transaction;
    create_transaction(&transaction, "1234567890", "Deposit", 500.00, "2023-03-08");

    // Print the customer.
    printf("Customer:\n");
    print_customer(&customer);

    // Print the transaction.
    printf("\nTransaction:\n");
    print_transaction(&transaction);

    return 0;
}