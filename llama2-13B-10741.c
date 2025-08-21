//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNT_NUMBER 100
#define MAX_DEPOSIT 1000
#define MAX_WITHDRAW 500

// Structure to store customer information
typedef struct {
    int account_number;
    double balance;
} customer_info;

// Function to deposit money
void deposit(customer_info *customer, double amount) {
    if (amount > MAX_DEPOSIT) {
        printf("Invalid amount! Maximum deposit is %d\n", MAX_DEPOSIT);
        return;
    }
    customer->balance += amount;
    printf("Deposit successful! Balance is now %f\n", customer->balance);
}

// Function to withdraw money
void withdraw(customer_info *customer, double amount) {
    if (amount > customer->balance) {
        printf("Insufficient balance! Balance is %f\n", customer->balance);
        return;
    }
    customer->balance -= amount;
    printf("Withdrawal successful! Balance is now %f\n", customer->balance);
}

// Function to check for invalid transactions
void check_invalid(customer_info *customer, double amount) {
    if (amount < 0) {
        printf("Invalid amount! Must be positive\n");
        return;
    }
    if (amount > MAX_WITHDRAW) {
        printf("Invalid amount! Maximum withdrawal is %d\n", MAX_WITHDRAW);
        return;
    }
}

int main() {
    // Create an array to store customer information
    customer_info customers[MAX_ACCOUNT_NUMBER];

    // Initialize the array with default values
    for (int i = 0; i < MAX_ACCOUNT_NUMBER; i++) {
        customers[i].account_number = i + 1;
        customers[i].balance = 0;
    }

    // Demonstrate deposit and withdrawal functions
    for (int i = 0; i < MAX_ACCOUNT_NUMBER; i++) {
        double amount = 500;
        deposit(&customers[i], amount);
        withdraw(&customers[i], amount);
    }

    // Demonstrate check_invalid function
    for (int i = 0; i < MAX_ACCOUNT_NUMBER; i++) {
        double amount = -100;
        check_invalid(&customers[i], amount);
        amount = 1000;
        check_invalid(&customers[i], amount);
    }

    return 0;
}