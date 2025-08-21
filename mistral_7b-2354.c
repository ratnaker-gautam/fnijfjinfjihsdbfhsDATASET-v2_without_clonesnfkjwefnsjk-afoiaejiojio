//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BALANCE 1000000.0
#define MAX_NAME_LENGTH 50
#define NUM_ACCOUNTS 1000

typedef struct {
    char name[MAX_NAME_LENGTH + 1];
    float balance;
} Account;

Account accounts[NUM_ACCOUNTS];

int find_account_index(char *name);
void deposit(char *name, float amount);
void withdraw(char *name, float amount);
void print_account(int index);

int main() {
    char command[10], name[MAX_NAME_LENGTH + 1];
    float amount;
    int index;

    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        strcpy(accounts[i].name, "");
        accounts[i].balance = 0.0;
    }

    while (1) {
        printf("Enter command (deposit, withdraw, print, quit): ");
        scanf("%s", command);

        if (strcmp(command, "quit") == 0) {
            break;
        }

        if (strcmp(command, "deposit") == 0) {
            printf("Enter account name: ");
            scanf("%s", name);
            printf("Enter deposit amount: ");
            scanf("%f", &amount);

            if ((index = find_account_index(name)) != -1) {
                if (accounts[index].balance + amount > MAX_BALANCE) {
                    printf("Error: Maximum balance exceeded.\n");
                } else {
                    deposit(name, amount);
                    printf("Deposit successful.\n");
                }
            } else {
                printf("Error: Account not found.\n");
            }
        } else if (strcmp(command, "withdraw") == 0) {
            printf("Enter account name: ");
            scanf("%s", name);
            printf("Enter withdrawal amount: ");
            scanf("%f", &amount);

            if ((index = find_account_index(name)) != -1) {
                if (accounts[index].balance - amount < 0.0) {
                    printf("Error: Insufficient balance.\n");
                } else {
                    withdraw(name, amount);
                    printf("Withdrawal successful.\n");
                }
            } else {
                printf("Error: Account not found.\n");
            }
        } else if (strcmp(command, "print") == 0) {
            printf("Enter account name: ");
            scanf("%s", name);

            if ((index = find_account_index(name)) != -1) {
                print_account(index);
            } else {
                printf("Error: Account not found.\n");
            }
        } else {
            printf("Error: Unknown command.\n");
        }
    }

    return 0;
}

int find_account_index(char *name) {
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void deposit(char *name, float amount) {
    int index = find_account_index(name);
    accounts[index].balance += amount;
}

void withdraw(char *name, float amount) {
    int index = find_account_index(name);
    accounts[index].balance -= amount;
}

void print_account(int index) {
    printf("Name: %s\n", accounts[index].name);
    printf("Balance: %.2f\n", accounts[index].balance);
}