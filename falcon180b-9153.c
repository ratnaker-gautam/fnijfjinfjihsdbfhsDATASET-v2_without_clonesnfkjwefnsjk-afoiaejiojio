//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    char name[80];
    double balance;
} account;

void create_account(account *a, char *name) {
    strcpy(a->name, name);
    a->balance = 0.0;
}

void deposit(account *a, double amount) {
    a->balance += amount;
}

void withdraw(account *a, double amount) {
    if (a->balance >= amount) {
        a->balance -= amount;
    } else {
        printf("Insufficient funds\n");
    }
}

void transfer(account *from, account *to, double amount) {
    withdraw(from, amount);
    deposit(to, amount);
}

void print_account(account a) {
    printf("Name: %s\nBalance: $%.2f\n", a.name, a.balance);
}

int main() {
    account checking, savings;
    create_account(&checking, "Checking");
    create_account(&savings, "Savings");

    deposit(&checking, 1000.0);
    deposit(&savings, 5000.0);

    print_account(checking);
    print_account(savings);

    transfer(&checking, &savings, 2000.0);

    print_account(checking);
    print_account(savings);

    return 0;
}