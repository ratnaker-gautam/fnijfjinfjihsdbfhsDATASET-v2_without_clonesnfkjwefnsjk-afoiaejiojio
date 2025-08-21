//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ACCOUNTS 100
#define MAX_NAME_LEN 50
#define MAX_ACCOUNT_LEN 20

struct account {
    char name[MAX_NAME_LEN];
    char account_number[MAX_ACCOUNT_LEN];
    double balance;
};

void print_menu(void) {
    printf("1. View account balance\n");
    printf("2. Deposit money\n");
    printf("3. Withdraw money\n");
    printf("4. Exit\n");
}

int main(void) {
    struct account accounts[MAX_ACCOUNTS];
    int num_accounts = 0;
    int account_id = 0;
    char input[100];

    while (1) {
        print_menu();
        printf("Enter your choice: ");
        fgets(input, sizeof(input), stdin);
        int choice = atoi(input);

        switch (choice) {
            case 1:
                printf("Enter account ID: ");
                fgets(input, sizeof(input), stdin);
                account_id = atoi(input);

                if (account_id >= 0 && account_id < num_accounts) {
                    printf("Balance: %.2f\n", accounts[account_id].balance);
                } else {
                    printf("Invalid account ID.\n");
                }
                break;
            case 2:
                printf("Enter account ID: ");
                fgets(input, sizeof(input), stdin);
                account_id = atoi(input);

                if (account_id >= 0 && account_id < num_accounts) {
                    printf("Enter amount to deposit: ");
                    fgets(input, sizeof(input), stdin);
                    double amount = atof(input);
                    accounts[account_id].balance += amount;
                    printf("Balance: %.2f\n", accounts[account_id].balance);
                } else {
                    printf("Invalid account ID.\n");
                }
                break;
            case 3:
                printf("Enter account ID: ");
                fgets(input, sizeof(input), stdin);
                account_id = atoi(input);

                if (account_id >= 0 && account_id < num_accounts) {
                    printf("Enter amount to withdraw: ");
                    fgets(input, sizeof(input), stdin);
                    double amount = atof(input);
                    if (amount > accounts[account_id].balance) {
                        printf("Insufficient balance.\n");
                    } else {
                        accounts[account_id].balance -= amount;
                        printf("Balance: %.2f\n", accounts[account_id].balance);
                    }
                } else {
                    printf("Invalid account ID.\n");
                }
                break;
            case 4:
                return 0;
                break;
            default:
                printf("Invalid input.\n");
        }
    }

    return 0;
}