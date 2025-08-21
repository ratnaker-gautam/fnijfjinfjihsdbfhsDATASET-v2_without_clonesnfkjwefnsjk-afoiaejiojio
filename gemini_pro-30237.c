//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int account_number;
    double balance;
} customer;

int main() {
    // Create an array of customers
    customer customers[] = {
        {"John Doe", 123456789, 1000.00},
        {"Jane Doe", 987654321, 2000.00},
        {"Bob Smith", 112233445, 3000.00}
    };

    // Get the number of customers
    int num_customers = sizeof(customers) / sizeof(customer);

    // Get the user's input
    int account_number;
    printf("Enter your account number: ");
    scanf("%d", &account_number);

    // Find the customer by account number
    customer *customer = NULL;
    for (int i = 0; i < num_customers; i++) {
        if (customers[i].account_number == account_number) {
            customer = &customers[i];
            break;
        }
    }

    // If the customer was not found, print an error message
    if (customer == NULL) {
        printf("Invalid account number.\n");
        return 1;
    }

    // Print the customer's information
    printf("Name: %s\n", customer->name);
    printf("Account number: %d\n", customer->account_number);
    printf("Balance: $%.2f\n", customer->balance);

    // Get the user's input
    int choice;
    printf("What do you want to do?\n");
    printf("1. Deposit\n");
    printf("2. Withdraw\n");
    printf("3. Exit\n");
    scanf("%d", &choice);

    // Perform the user's choice
    switch (choice) {
        case 1:
            // Get the amount to deposit
            double amount;
            printf("Enter the amount to deposit: ");
            scanf("%lf", &amount);

            // Deposit the amount
            customer->balance += amount;

            // Print the new balance
            printf("New balance: $%.2f\n", customer->balance);
            break;
        case 2:
            // Get the amount to withdraw
            printf("Enter the amount to withdraw: ");
            scanf("%lf", &amount);

            // Withdraw the amount
            customer->balance -= amount;

            // Print the new balance
            printf("New balance: $%.2f\n", customer->balance);
            break;
        case 3:
            // Exit the program
            return 0;
        default:
            // Print an error message
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}