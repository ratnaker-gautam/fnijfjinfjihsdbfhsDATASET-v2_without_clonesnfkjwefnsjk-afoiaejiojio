//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Customer {
    char name[50];
    char account_number[20];
    double balance;
} Customer;

int main() {
    // Create an array of 10 customers
    Customer customers[10];

    // Initialize the customers
    for (int i = 0; i < 10; i++) {
        strcpy(customers[i].name, "Customer");
        sprintf(customers[i].account_number, "%d", i);
        customers[i].balance = 0.0;
    }

    // Get the user's input
    int choice;
    do {
        printf("1. Create an account\n");
        printf("2. Deposit money\n");
        printf("3. Withdraw money\n");
        printf("4. Check balance\n");
        printf("5. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the user's choice
        switch (choice) {
            case 1:
                // Create an account
                printf("Enter your name: ");
                scanf("%s", customers[9].name);
                printf("Enter your account number: ");
                scanf("%s", customers[9].account_number);
                printf("Enter your initial deposit: ");
                scanf("%lf", &customers[9].balance);
                break;
            case 2:
                // Deposit money
                char account_number[20];
                printf("Enter your account number: ");
                scanf("%s", account_number);
                int index = -1;
                for (int i = 0; i < 10; i++) {
                    if (strcmp(customers[i].account_number, account_number) == 0) {
                        index = i;
                        break;
                    }
                }
                if (index == -1) {
                    printf("Account number not found.\n");
                } else {
                    double amount;
                    printf("Enter the amount you want to deposit: ");
                    scanf("%lf", &amount);
                    customers[index].balance += amount;
                }
                break;
            case 3:
                // Withdraw money
                printf("Enter your account number: ");
                scanf("%s", account_number);
                index = -1;
                for (int i = 0; i < 10; i++) {
                    if (strcmp(customers[i].account_number, account_number) == 0) {
                        index = i;
                        break;
                    }
                }
                if (index == -1) {
                    printf("Account number not found.\n");
                } else {
                    double amount;
                    printf("Enter the amount you want to withdraw: ");
                    scanf("%lf", &amount);
                    if (amount > customers[index].balance) {
                        printf("Insufficient funds.\n");
                    } else {
                        customers[index].balance -= amount;
                    }
                }
                break;
            case 4:
                // Check balance
                printf("Enter your account number: ");
                scanf("%s", account_number);
                index = -1;
                for (int i = 0; i < 10; i++) {
                    if (strcmp(customers[i].account_number, account_number) == 0) {
                        index = i;
                        break;
                    }
                }
                if (index == -1) {
                    printf("Account number not found.\n");
                } else {
                    printf("Your balance is: %.2lf\n", customers[index].balance);
                }
                break;
            case 5:
                // Quit
                printf("Thank you for using our banking system.\n");
                break;
            default:
                // Invalid choice
                printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}