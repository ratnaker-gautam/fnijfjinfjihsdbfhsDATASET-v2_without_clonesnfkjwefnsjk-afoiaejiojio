//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 10

typedef struct Customer {
    char name[50];
    int account_no;
    double balance;
} Customer;

Customer customers[MAX_CUSTOMERS];

void deposit(int account_no, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_no == account_no) {
            customers[i].balance += amount;
            printf("Deposit successful.\n");
            return;
        }
    }

    printf("Account not found.\n");
}

void withdraw(int account_no, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_no == account_no) {
            if (amount <= customers[i].balance) {
                customers[i].balance -= amount;
                printf("Withdrawal successful.\n");
                return;
            } else {
                printf("Insufficient funds.\n");
            }
        }
    }

    printf("Account not found.\n");
}

void transfer(int from_account_no, int to_account_no, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_no == from_account_no) {
            if (amount <= customers[i].balance) {
                customers[i].balance -= amount;
                for (int j = 0; j < MAX_CUSTOMERS; j++) {
                    if (customers[j].account_no == to_account_no) {
                        customers[j].balance += amount;
                        printf("Transfer successful.\n");
                        return;
                    }
                }
            } else {
                printf("Insufficient funds.\n");
            }
        }
    }

    printf("Account not found.\n");
}

int main() {
    int choice;
    int account_no;
    double amount;

    // Initialize customers
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].account_no = 0;
        customers[i].balance = 0.0;
    }

    // Menu loop
    while (1) {
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Transfer\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter your account number: ");
                scanf("%d", &account_no);
                printf("Enter the amount you want to deposit: ");
                scanf("%lf", &amount);
                deposit(account_no, amount);
                break;
            case 2:
                printf("Enter your account number: ");
                scanf("%d", &account_no);
                printf("Enter the amount you want to withdraw: ");
                scanf("%lf", &amount);
                withdraw(account_no, amount);
                break;
            case 3:
                printf("Enter your account number: ");
                scanf("%d", &account_no);
                printf("Enter the account number of the recipient: ");
                scanf("%d", &account_no);
                printf("Enter the amount you want to transfer: ");
                scanf("%lf", &amount);
                transfer(account_no, account_no, amount);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}