//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_CUSTOMERS 10

typedef struct customer {
    char name[50];
    int account_number;
    double balance;
} customer;

customer customers[MAX_CUSTOMERS];

void deposit(int account_number, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            customers[i].balance += amount;
            break;
        }
    }
}

void withdraw(int account_number, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            if (amount <= customers[i].balance) {
                customers[i].balance -= amount;
                break;
            } else {
                printf("Insufficient funds.\n");
            }
        }
    }
}

void transfer(int from_account_number, int to_account_number, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == from_account_number) {
            if (amount <= customers[i].balance) {
                deposit(to_account_number, amount);
                customers[i].balance -= amount;
                break;
            } else {
                printf("Insufficient funds.\n");
            }
        }
    }
}

int main() {
    int choice;
    int account_number;
    double amount;

    // Initialize customers
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].account_number = 0;
        customers[i].balance = 0.0;
    }

    // Main loop
    while (1) {
        printf("Enter your choice:\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Transfer\n");
        printf("4. Exit\n");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter account number:");
                scanf("%d", &account_number);
                printf("Enter amount:");
                scanf("%lf", &amount);
                deposit(account_number, amount);
                break;
            case 2:
                printf("Enter account number:");
                scanf("%d", &account_number);
                printf("Enter amount:");
                scanf("%lf", &amount);
                withdraw(account_number, amount);
                break;
            case 3:
                printf("Enter account number from:");
                scanf("%d", &account_number);
                printf("Enter account number to:");
                scanf("%d", &account_number);
                printf("Enter amount:");
                scanf("%lf", &amount);
                transfer(account_number, account_number, amount);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}