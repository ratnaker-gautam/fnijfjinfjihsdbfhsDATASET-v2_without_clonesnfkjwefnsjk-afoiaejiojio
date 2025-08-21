//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNT 100
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 10

// struct to hold customer information
typedef struct customer {
    char name[MAX_NAME_LEN];
    int account_number;
    int balance;
} customer;

customer customers[MAX_ACCOUNT];
int num_customers = 0;

// function to add a new customer
void add_customer(const char *name, int account_number, int balance) {
    customer new_customer;
    strncpy(new_customer.name, name, MAX_NAME_LEN);
    new_customer.account_number = account_number;
    new_customer.balance = balance;

    // check if there's space in the customer array
    if (num_customers >= MAX_ACCOUNT) {
        fprintf(stderr, "Too many customers, can't add new one.\n");
        return;
    }

    customers[num_customers++] = new_customer;
}

// function to display all customers
void display_customers() {
    for (int i = 0; i < num_customers; i++) {
        printf("Account %d: %s, balance: %d\n", customers[i].account_number, customers[i].name, customers[i].balance);
    }
}

// function to deposit money into an account
void deposit(int account_number, int amount) {
    // find the customer with the given account number
    for (int i = 0; i < num_customers; i++) {
        if (customers[i].account_number == account_number) {
            customers[i].balance += amount;
            break;
        }
    }
}

// function to withdraw money from an account
void withdraw(int account_number, int amount) {
    // find the customer with the given account number
    for (int i = 0; i < num_customers; i++) {
        if (customers[i].account_number == account_number) {
            if (customers[i].balance >= amount) {
                customers[i].balance -= amount;
                break;
            } else {
                fprintf(stderr, "Insufficient funds.\n");
            }
        }
    }
}

int main() {
    add_customer("Alice", 123, 1000);
    add_customer("Bob", 456, 500);

    display_customers();

    deposit(123, 500);
    withdraw(123, 200);

    display_customers();

    return 0;
}