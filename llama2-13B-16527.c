//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

// Structure to hold customer information
typedef struct {
    int account_no;
    double balance;
} customer_info_t;

// Function to deposit funds
void deposit(customer_info_t *customer, double amount) {
    customer->balance += amount;
    printf("Deposit successful! Your new balance is: %f\n", customer->balance);
}

// Function to withdraw funds
void withdraw(customer_info_t *customer, double amount) {
    if (customer->balance >= amount) {
        customer->balance -= amount;
        printf("Withdrawal successful! Your new balance is: %f\n", customer->balance);
    } else {
        printf("Insufficient funds! You cannot withdraw more than your current balance of %f\n", customer->balance);
    }
}

// Function to calculate interest
void calculate_interest(customer_info_t *customer) {
    double interest = customer->balance * 0.05; // Interest rate of 5% per annum
    customer->balance += interest;
    printf("Interest added to your account! Your new balance is: %f\n", customer->balance);
}

// Main function
int main() {
    // Create a new customer
    customer_info_t customer = {1234, 1000.00};

    // Deposit funds
    deposit(&customer, 500.00);
    deposit(&customer, 2000.00);

    // Withdraw funds
    withdraw(&customer, 1500.00);

    // Calculate interest
    calculate_interest(&customer);

    // Print the customer's current balance
    printf("Your current balance is: %f\n", customer.balance);

    return 0;
}