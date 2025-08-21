//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 1000

struct account {
    char name[50];
    int balance;
    char account_number[10];
};

struct account accounts[MAX_ACCOUNTS];

void init_accounts() {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i].balance = 0;
    }
}

void add_account(char* name, int balance, char* account_number) {
    int index = find_account(account_number);
    if (index != -1) {
        printf("Account already exists!\n");
        return;
    }
    strcpy(accounts[MAX_ACCOUNTS - 1].name, name);
    accounts[MAX_ACCOUNTS - 1].balance = balance;
    strcpy(accounts[MAX_ACCOUNTS - 1].account_number, account_number);
    printf("Account created!\n");
}

int find_account(char* account_number) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (strcmp(accounts[i].account_number, account_number) == 0) {
            return i;
        }
    }
    return -1;
}

void deposit(char* account_number, int amount) {
    int index = find_account(account_number);
    if (index == -1) {
        printf("Account not found!\n");
        return;
    }
    accounts[index].balance += amount;
    printf("Deposit successful!\n");
}

void withdraw(char* account_number, int amount) {
    int index = find_account(account_number);
    if (index == -1) {
        printf("Account not found!\n");
        return;
    }
    if (accounts[index].balance < amount) {
        printf("Insufficient funds!\n");
        return;
    }
    accounts[index].balance -= amount;
    printf("Withdrawal successful!\n");
}

int main() {
    init_accounts();

    add_account("Alice", 1000, "123456");
    add_account("Bob", 2000, "234567");
    add_account("Charlie", 3000, "345678");

    deposit("123456", 500);
    deposit("234567", 1000);
    deposit("345678", 1500);

    withdraw("123456", 250);
    withdraw("234567", 500);
    withdraw("345678", 750);

    printf("Account 123456 balance: %d\n", accounts[0].balance);
    printf("Account 234567 balance: %d\n", accounts[1].balance);
    printf("Account 345678 balance: %d\n", accounts[2].balance);

    return 0;
}