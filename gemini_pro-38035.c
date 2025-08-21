//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    char name[100];
    int account_number;
    double balance;
} customer;

typedef struct {
    int resource_id;
    int max_instances;
    int allocated_instances;
    int available_instances;
} resource;

int main() {
    // Initialize the banking system
    const int num_customers = 10;
    const int num_resources = 5;

    customer customers[num_customers];
    resource resources[num_resources];

    // Populate the banking system with sample data
    for (int i = 0; i < num_customers; i++) {
        sprintf(customers[i].name, "Customer %d", i);
        customers[i].account_number = i + 1;
        customers[i].balance = 1000.0;
    }

    for (int i = 0; i < num_resources; i++) {
        resources[i].resource_id = i + 1;
        resources[i].max_instances = 10;
        resources[i].allocated_instances = 0;
        resources[i].available_instances = 10;
    }

    // Process a series of banking transactions
    char command[100];
    while (true) {
        printf("Enter a command (withdraw, deposit, transfer, or quit): ");
        scanf("%s", command);

        if (strcmp(command, "withdraw") == 0) {
            // Withdraw money from a customer's account
            int account_number;
            double amount;

            printf("Enter the account number: ");
            scanf("%d", &account_number);

            printf("Enter the amount to withdraw: ");
            scanf("%lf", &amount);

            // Validate the withdrawal request
            if (account_number < 1 || account_number > num_customers) {
                printf("Invalid account number\n");
            } else if (amount <= 0) {
                printf("Invalid amount\n");
            } else if (amount > customers[account_number - 1].balance) {
                printf("Insufficient funds\n");
            } else {
                // Withdraw the money
                customers[account_number - 1].balance -= amount;
                printf("Withdrawal successful\n");
            }
        } else if (strcmp(command, "deposit") == 0) {
            // Deposit money into a customer's account
            int account_number;
            double amount;

            printf("Enter the account number: ");
            scanf("%d", &account_number);

            printf("Enter the amount to deposit: ");
            scanf("%lf", &amount);

            // Validate the deposit request
            if (account_number < 1 || account_number > num_customers) {
                printf("Invalid account number\n");
            } else if (amount <= 0) {
                printf("Invalid amount\n");
            } else {
                // Deposit the money
                customers[account_number - 1].balance += amount;
                printf("Deposit successful\n");
            }
        } else if (strcmp(command, "transfer") == 0) {
            // Transfer money between two customer accounts
            int from_account_number;
            int to_account_number;
            double amount;

            printf("Enter the account number to transfer from: ");
            scanf("%d", &from_account_number);

            printf("Enter the account number to transfer to: ");
            scanf("%d", &to_account_number);

            printf("Enter the amount to transfer: ");
            scanf("%lf", &amount);

            // Validate the transfer request
            if (from_account_number < 1 || from_account_number > num_customers) {
                printf("Invalid account number\n");
            } else if (to_account_number < 1 || to_account_number > num_customers) {
                printf("Invalid account number\n");
            } else if (amount <= 0) {
                printf("Invalid amount\n");
            } else if (amount > customers[from_account_number - 1].balance) {
                printf("Insufficient funds\n");
            } else {
                // Transfer the money
                customers[from_account_number - 1].balance -= amount;
                customers[to_account_number - 1].balance += amount;
                printf("Transfer successful\n");
            }
        } else if (strcmp(command, "quit") == 0) {
            // Exit the banking system
            printf("Exiting the banking system\n");
            break;
        } else {
            // Invalid command
            printf("Invalid command\n");
        }
    }

    return 0;
}