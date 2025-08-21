//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Account {
    int accountNumber;
    char name[50];
    float balance;
} Account;

void deposit(Account* account, float amount) {
    account->balance += amount;
    printf("Deposit of %.2f successful. New balance: %.2f\n", amount, account->balance);
}

void withdraw(Account* account, float amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
        printf("Withdrawal of %.2f successful. New balance: %.2f\n", amount, account->balance);
    } else {
        printf("Insufficient funds. Withdrawal failed.\n");
    }
}

void transfer(Account* from, Account* to, float amount) {
    if (from->balance >= amount) {
        from->balance -= amount;
        to->balance += amount;
        printf("Transfer of %.2f from %d to %d successful.\n", amount, from->accountNumber, to->accountNumber);
    } else {
        printf("Insufficient funds. Transfer failed.\n");
    }
}

void printAccount(Account account) {
    printf("Account Number: %d\n", account.accountNumber);
    printf("Name: %s\n", account.name);
    printf("Balance: %.2f\n", account.balance);
}

int main() {
    Account a1 = {1, "John Doe", 1000.00};
    Account a2 = {2, "Jane Doe", 500.00};

    printf("Initial state:\n");
    printAccount(a1);
    printAccount(a2);

    deposit(&a1, 200.00);
    deposit(&a2, 150.00);

    printf("\nAfter deposit:\n");
    printAccount(a1);
    printAccount(a2);

    withdraw(&a1, 300.00);
    withdraw(&a2, 120.00);

    printf("\nAfter withdrawal:\n");
    printAccount(a1);
    printAccount(a2);

    transfer(&a1, &a2, 500.00);
    transfer(&a2, &a1, 250.00);

    printf("\nAfter transfer:\n");
    printAccount(a1);
    printAccount(a2);

    return 0;
}