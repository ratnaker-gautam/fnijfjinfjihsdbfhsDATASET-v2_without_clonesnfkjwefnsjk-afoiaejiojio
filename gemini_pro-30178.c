//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int account_number;
    double balance;
} account;

int main() {
    account accounts[100];
    int num_accounts = 0;

    while (1) {
        int choice;
        printf("1. Create account\n2. Deposit money\n3. Withdraw money\n4. Check balance\n5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                accounts[num_accounts].name = malloc(50);
                printf("Enter name: ");
                scanf("%s", accounts[num_accounts].name);
                printf("Enter account number: ");
                scanf("%d", &accounts[num_accounts].account_number);
                printf("Enter initial balance: ");
                scanf("%lf", &accounts[num_accounts].balance);
                num_accounts++;
                break;
            case 2:
                int account_number;
                double amount;
                printf("Enter account number: ");
                scanf("%d", &account_number);
                printf("Enter amount to deposit: ");
                scanf("%lf", &amount);
                for (int i = 0; i < num_accounts; i++) {
                    if (accounts[i].account_number == account_number) {
                        accounts[i].balance += amount;
                        break;
                    }
                }
                break;
            case 3:
                int account_number2;
                double amount2;
                printf("Enter account number: ");
                scanf("%d", &account_number2);
                printf("Enter amount to withdraw: ");
                scanf("%lf", &amount2);
                for (int i = 0; i < num_accounts; i++) {
                    if (accounts[i].account_number == account_number2) {
                        if (accounts[i].balance >= amount2) {
                            accounts[i].balance -= amount2;
                            break;
                        } else {
                            printf("Insufficient funds\n");
                            break;
                        }
                    }
                }
                break;
            case 4:
                int account_number3;
                printf("Enter account number: ");
                scanf("%d", &account_number3);
                for (int i = 0; i < num_accounts; i++) {
                    if (accounts[i].account_number == account_number3) {
                        printf("Balance: %.2lf\n", accounts[i].balance);
                        break;
                    }
                }
                break;
            case 5:
                exit(0);
        }
    }

    return 0;
}