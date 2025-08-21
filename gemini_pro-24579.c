//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct bank_account {
    char name[50];
    int account_number;
    float balance;
};

int main() {
    struct bank_account accounts[100];
    int num_accounts = 0;

    while (1) {
        int choice;
        printf("1. Create account\n");
        printf("2. Deposit money\n");
        printf("3. Withdraw money\n");
        printf("4. Check balance\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (num_accounts >= 100) {
                    printf("Cannot create more than 100 accounts.\n");
                } else {
                    printf("Enter your name: ");
                    scanf("%s", accounts[num_accounts].name);
                    printf("Enter your account number: ");
                    scanf("%d", &accounts[num_accounts].account_number);
                    printf("Enter your initial deposit: ");
                    scanf("%f", &accounts[num_accounts].balance);
                    num_accounts++;
                }
                break;
            case 2:
                int account_number;
                float amount;
                printf("Enter your account number: ");
                scanf("%d", &account_number);
                int found = 0;
                for (int i = 0; i < num_accounts; i++) {
                    if (accounts[i].account_number == account_number) {
                        printf("Enter the amount you want to deposit: ");
                        scanf("%f", &amount);
                        accounts[i].balance += amount;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("Account number not found.\n");
                }
                break;
            case 3:
                printf("Enter your account number: ");
                scanf("%d", &account_number);
                found = 0;
                for (int i = 0; i < num_accounts; i++) {
                    if (accounts[i].account_number == account_number) {
                        printf("Enter the amount you want to withdraw: ");
                        scanf("%f", &amount);
                        if (amount > accounts[i].balance) {
                            printf("Insufficient balance.\n");
                        } else {
                            accounts[i].balance -= amount;
                        }
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("Account number not found.\n");
                }
                break;
            case 4:
                printf("Enter your account number: ");
                scanf("%d", &account_number);
                found = 0;
                for (int i = 0; i < num_accounts; i++) {
                    if (accounts[i].account_number == account_number) {
                        printf("Your balance is: %.2f\n", accounts[i].balance);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("Account number not found.\n");
                }
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}