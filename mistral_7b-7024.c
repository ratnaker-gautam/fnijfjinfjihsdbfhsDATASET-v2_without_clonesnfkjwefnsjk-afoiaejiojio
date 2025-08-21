//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT 10000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int account_number;
    float balance;
} Record;

Record records[MAX_RECORDS];

void initialize_records() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        records[i].balance = 0;
    }
}

void deposit(int account_number, float amount) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].account_number == account_number) {
            records[i].balance += amount;
            printf("Deposit successful.\n");
            return;
        }
    }
    printf("Account not found.\n");
}

void withdraw(int account_number, float amount) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].account_number == account_number && records[i].balance >= amount) {
            records[i].balance -= amount;
            printf("Withdrawal successful.\n");
            return;
        }
    }
    printf("Insufficient balance.\n");
}

void display_menu() {
    printf("\nBanking System Menu:\n");
    printf("1. Deposit\n");
    printf("2. Withdraw\n");
    printf("3. Check Balance\n");
    printf("4. Exit\n");
}

int main() {
    int choice;
    initialize_records();

    while (1) {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                int account_number;
                float amount;
                printf("Enter account number: ");
                scanf("%d", &account_number);
                printf("Enter amount: ");
                scanf("%f", &amount);
                deposit(account_number, amount);
                break;
            }
            case 2: {
                int account_number;
                float amount;
                printf("Enter account number: ");
                scanf("%d", &account_number);
                printf("Enter amount: ");
                scanf("%f", &amount);
                withdraw(account_number, amount);
                break;
            }
            case 3: {
                int account_number;
                printf("Enter account number: ");
                scanf("%d", &account_number);
                for (int i = 0; i < MAX_RECORDS; i++) {
                    if (records[i].account_number == account_number) {
                        printf("Your balance is: %.2f\n", records[i].balance);
                        return 0;
                    }
                }
                printf("Account not found.\n");
                break;
            }
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}