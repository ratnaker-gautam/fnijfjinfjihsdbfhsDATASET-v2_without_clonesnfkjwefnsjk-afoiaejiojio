//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CUSTOMERS 100
#define MAX_ACCOUNTS 100
#define MIN_BALANCE 100
#define INTEREST_RATE 5

// Structure to store customer information
typedef struct {
    char name[50];
    char address[100];
    int account_no;
    double balance;
} customer_info;

// Array to store customer information
customer_info customers[MAX_CUSTOMERS];

// Function to get and print customer information
void print_customer(int account_no) {
    printf("Customer Information:\n");
    printf("Name: %s\n", customers[account_no].name);
    printf("Address: %s\n", customers[account_no].address);
    printf("Account No: %d\n", customers[account_no].account_no);
    printf("Balance: %f\n", customers[account_no].balance);
}

// Function to deposit money
void deposit(int account_no, double amount) {
    customers[account_no].balance += amount;
    printf("Customer %d: Deposited %f\n", account_no, amount);
}

// Function to withdraw money
void withdraw(int account_no, double amount) {
    if (customers[account_no].balance >= amount) {
        customers[account_no].balance -= amount;
        printf("Customer %d: Withdrew %f\n", account_no, amount);
    } else {
        printf("Insufficient balance\n");
    }
}

// Function to calculate interest
void calculate_interest(int account_no) {
    double interest = customers[account_no].balance * INTEREST_RATE / 100;
    customers[account_no].balance += interest;
    printf("Customer %d: Interest %f\n", account_no, interest);
}

int main() {
    int i, j;
    double amount;

    // Initialize customer information
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].balance = MIN_BALANCE;
        strcpy(customers[i].name, "Unknown");
        strcpy(customers[i].address, "Unknown");
        customers[i].account_no = i + 1;
    }

    // Add customers
    for (i = 0; i < 10; i++) {
        printf("Enter customer information (name, address, account no, balance): ");
        scanf("%49s %99s %d %lf", customers[i].name, customers[i].address, &customers[i].account_no, &customers[i].balance);
    }

    // Deposit and withdraw money
    printf("Enter deposit or withdraw amount: ");
    scanf("%lf", &amount);
    while (amount != 0) {
        if (amount > 0) {
            deposit(1, amount);
        } else {
            withdraw(1, -amount);
        }
        calculate_interest(1);
        amount = 0;
    }

    // Print final balances
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        print_customer(customers[i].account_no);
    }

    return 0;
}