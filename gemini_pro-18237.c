//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CUSTOMERS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    char name[50];
    char address[100];
    char phone[20];
    unsigned int account_number;
    double balance;
} customer;

typedef struct {
    unsigned int account_number;
    char type[20];
    double amount;
    char date[20];
    char time[20];
} transaction;

customer customers[MAX_CUSTOMERS];
transaction transactions[MAX_TRANSACTIONS];

int num_customers = 0;
int num_transactions = 0;

void add_customer(customer new_customer) {
    if (num_customers >= MAX_CUSTOMERS) {
        printf("Error: Maximum number of customers reached.\n");
        return;
    }

    customers[num_customers++] = new_customer;
}

void add_transaction(transaction new_transaction) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    transactions[num_transactions++] = new_transaction;
}

void print_customer(customer c) {
    printf("Name: %s\n", c.name);
    printf("Address: %s\n", c.address);
    printf("Phone: %s\n", c.phone);
    printf("Account Number: %u\n", c.account_number);
    printf("Balance: %.2f\n\n", c.balance);
}

void print_transaction(transaction t) {
    printf("Account Number: %u\n", t.account_number);
    printf("Type: %s\n", t.type);
    printf("Amount: %.2f\n", t.amount);
    printf("Date: %s\n", t.date);
    printf("Time: %s\n\n", t.time);
}

void print_all_customers() {
    for (int i = 0; i < num_customers; i++) {
        print_customer(customers[i]);
    }
}

void print_all_transactions() {
    for (int i = 0; i < num_transactions; i++) {
        print_transaction(transactions[i]);
    }
}

int main() {
    // Create some customers
    customer customer1 = {"Alice", "123 Main Street", "555-1212", 123456789, 1000.00};
    customer customer2 = {"Bob", "456 Elm Street", "555-1213", 987654321, 2000.00};
    customer customer3 = {"Charlie", "789 Oak Street", "555-1214", 111222333, 3000.00};

    // Add the customers to the system
    add_customer(customer1);
    add_customer(customer2);
    add_customer(customer3);

    // Create some transactions
    transaction transaction1 = {123456789, "Deposit", 100.00, "2023-01-01", "10:00:00"};
    transaction transaction2 = {987654321, "Withdrawal", 200.00, "2023-01-02", "11:00:00"};
    transaction transaction3 = {111222333, "Transfer", 300.00, "2023-01-03", "12:00:00"};

    // Add the transactions to the system
    add_transaction(transaction1);
    add_transaction(transaction2);
    add_transaction(transaction3);

    // Print all the customers
    printf("All customers:\n");
    print_all_customers();

    // Print all the transactions
    printf("All transactions:\n");
    print_all_transactions();

    return 0;
}