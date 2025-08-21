//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: high level of detail
#include <stdio.h>
#include <string.h>

#define MAX_ACCOUNTS 10

typedef struct {
    char name[50];
    float balance;
} Account;

Account accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void add_account(char *name, float initial_balance) {
    if (num_accounts < MAX_ACCOUNTS) {
        strcpy(accounts[num_accounts].name, name);
        accounts[num_accounts].balance = initial_balance;
        num_accounts++;
    } else {
        printf("Error: Maximum number of accounts reached.\n");
    }
}

void display_account(int index) {
    if (index >= 0 && index < num_accounts) {
        printf("Name: %s\n", accounts[index].name);
        printf("Balance: %.2f\n", accounts[index].balance);
    } else {
        printf("Error: Invalid account index.\n");
    }
}

void update_balance(int index, float amount) {
    if (index >= 0 && index < num_accounts) {
        accounts[index].balance += amount;
    } else {
        printf("Error: Invalid account index.\n");
    }
}

int main() {
    char name[50];
    int index;
    float amount;

    add_account("John Doe", 1000.00);
    add_account("Jane Doe", 500.00);

    printf("Account information:\n");
    for (int i = 0; i < num_accounts; i++) {
        display_account(i);
    }

    printf("\nDepositing $200 to account with name 'Joe':\n");
    strcpy(name, "Joe");
    for (index = 0; index < num_accounts; index++) {
        if (strcmp(accounts[index].name, name) == 0) {
            update_balance(index, 200.00);
            break;
        }
    }

    printf("Account information after deposit:\n");
    for (int i = 0; i < num_accounts; i++) {
        display_account(i);
    }

    return 0;
}