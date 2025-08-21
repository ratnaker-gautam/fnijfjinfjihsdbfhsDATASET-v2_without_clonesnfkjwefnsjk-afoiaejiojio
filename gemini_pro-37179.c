//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: excited
#include <stdio.h>
#include <stdlib.h>

// Declaring data structures
typedef struct Customer {
    char name[50];
    char account_number[20];
    float balance;
} Customer;

// Main function
int main() {
    // Initialize an array of 10 customers
    Customer customers[10];
    
    // Get customer details
    printf("Welcome to our Amazing Banking System! Let's start by creating your account.\n");
    for (int i = 0; i < 10; i++) {
        printf("\nCustomer %d:\n", i+1);
        printf("Enter your name: ");
        scanf("%s", customers[i].name);
        printf("Enter your account number: ");
        scanf("%s", customers[i].account_number);
        printf("Enter your initial balance: ");
        scanf("%f", &customers[i].balance);
    }
    
    // Display customer details
    printf("\nYour accounts have been successfully created! Here are your details:\n");
    for (int i = 0; i < 10; i++) {
        printf("\nCustomer %d:\n", i+1);
        printf("Name: %s\n", customers[i].name);
        printf("Account Number: %s\n", customers[i].account_number);
        printf("Balance: %.2f\n", customers[i].balance);
    }
    
    // Perform banking operations
    int choice;
    float amount;
    char account_number[20];
    
    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Transfer\n");
        printf("4. Check balance\n");
        printf("5. Exit\n");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter your account number: ");
                scanf("%s", account_number);
                printf("Enter the amount to deposit: ");
                scanf("%f", &amount);
                for (int i = 0; i < 10; i++) {
                    if (strcmp(customers[i].account_number, account_number) == 0) {
                        customers[i].balance += amount;
                        printf("Deposit successful! Your new balance is %.2f\n", customers[i].balance);
                        break;
                    }
                }
                break;
            case 2:
                printf("Enter your account number: ");
                scanf("%s", account_number);
                printf("Enter the amount to withdraw: ");
                scanf("%f", &amount);
                for (int i = 0; i < 10; i++) {
                    if (strcmp(customers[i].account_number, account_number) == 0) {
                        if (customers[i].balance >= amount) {
                            customers[i].balance -= amount;
                            printf("Withdrawal successful! Your new balance is %.2f\n", customers[i].balance);
                        } else {
                            printf("Insufficient balance! Your current balance is %.2f\n", customers[i].balance);
                        }
                        break;
                    }
                }
                break;
            case 3:
                char to_account_number[20];
                printf("Enter your account number: ");
                scanf("%s", account_number);
                printf("Enter the account number to transfer to: ");
                scanf("%s", to_account_number);
                printf("Enter the amount to transfer: ");
                scanf("%f", &amount);
                
                int from_index = -1, to_index = -1;
                for (int i = 0; i < 10; i++) {
                    if (strcmp(customers[i].account_number, account_number) == 0) {
                        from_index = i;
                    } else if (strcmp(customers[i].account_number, to_account_number) == 0) {
                        to_index = i;
                    }
                }
                
                if (from_index >= 0 && to_index >= 0) {
                    if (customers[from_index].balance >= amount) {
                        customers[from_index].balance -= amount;
                        customers[to_index].balance += amount;
                        printf("Transfer successful! Your new balance is %.2f\n", customers[from_index].balance);
                        printf("Receiver's new balance is %.2f\n", customers[to_index].balance);
                    } else {
                        printf("Insufficient balance! Your current balance is %.2f\n", customers[from_index].balance);
                    }
                } else {
                    printf("Invalid account number(s)!\n");
                }
                break;
            case 4:
                printf("Enter your account number: ");
                scanf("%s", account_number);
                for (int i = 0; i < 10; i++) {
                    if (strcmp(customers[i].account_number, account_number) == 0) {
                        printf("Your balance is %.2f\n", customers[i].balance);
                        break;
                    }
                }
                break;
            case 5:
                printf("Thank you for banking with us! Have a great day!\n");
                exit(0);
            default:
                printf("Invalid choice! Please enter a number between 1 and 5.\n");
        }
    }
    
    return 0;
}