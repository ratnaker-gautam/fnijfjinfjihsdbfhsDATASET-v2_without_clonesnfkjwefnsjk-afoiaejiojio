//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int accountNumber;
    char name[50];
    float balance;
} Account;

int main() {
    Account accounts[100];
    int numAccounts = 0;

    // Initialize accounts with default values
    for (int i = 0; i < 100; i++) {
        accounts[i].accountNumber = i;
        strcpy(accounts[i].name, "Unassigned");
        accounts[i].balance = 0.0;
    }

    int choice;
    while (1) {
        printf("\nBanking Record System\n");
        printf("1. Create Account\n2. Deposit\n3. Withdraw\n4. Check Balance\n5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            // Create Account
            printf("Enter name: ");
            scanf("%s", accounts[numAccounts].name);
            printf("Enter initial deposit: ");
            scanf("%f", &accounts[numAccounts].balance);
            numAccounts++;
            break;
        case 2:
            // Deposit
            printf("Enter account number: ");
            scanf("%d", &accounts[numAccounts - 1].accountNumber);
            printf("Enter amount to deposit: ");
            scanf("%f", &accounts[numAccounts - 1].balance);
            break;
        case 3:
            // Withdraw
            printf("Enter account number: ");
            scanf("%d", &accounts[numAccounts - 1].accountNumber);
            printf("Enter amount to withdraw: ");
            scanf("%f", &accounts[numAccounts - 1].balance);
            break;
        case 4:
            // Check Balance
            printf("Enter account number: ");
            scanf("%d", &accounts[numAccounts - 1].accountNumber);
            printf("Balance: %.2f\n", accounts[numAccounts - 1].balance);
            break;
        case 5:
            // Exit
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}