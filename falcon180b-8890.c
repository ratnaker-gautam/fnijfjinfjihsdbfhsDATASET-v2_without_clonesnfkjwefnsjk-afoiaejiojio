//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char name[50];
    double balance;
    time_t last_update;
} account;

void create_account(account *a) {
    printf("Enter account name: ");
    scanf("%s", a->name);
    printf("Enter initial balance: ");
    scanf("%lf", &a->balance);
    a->last_update = time(NULL);
}

void display_accounts(account a[], int n) {
    printf("\nAccount Name\tBalance\tLast Updated\n");
    for (int i = 0; i < n; i++) {
        printf("%s\t%.2lf\t%s\n", a[i].name, a[i].balance, ctime(&a[i].last_update));
    }
}

void deposit(account *a) {
    printf("\nEnter amount to deposit: ");
    scanf("%lf", &a->balance);
    a->last_update = time(NULL);
    printf("\nDeposit successful! New balance: %.2lf\n", a->balance);
}

void withdraw(account *a) {
    printf("\nEnter amount to withdraw: ");
    scanf("%lf", &a->balance);
    if (a->balance < 0) {
        printf("\nInsufficient funds!\n");
    } else {
        a->last_update = time(NULL);
        printf("\nWithdrawal successful! New balance: %.2lf\n", a->balance);
    }
}

void main() {
    int n;
    printf("\nEnter number of accounts: ");
    scanf("%d", &n);
    account a[n];
    for (int i = 0; i < n; i++) {
        create_account(&a[i]);
    }
    int choice;
    do {
        printf("\n\nPersonal Finance Planner\n");
        printf("1. Display Accounts\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                display_accounts(a, n);
                break;
            case 2:
                printf("\nEnter account number: ");
                scanf("%d", &choice);
                deposit(&a[choice]);
                break;
            case 3:
                printf("\nEnter account number: ");
                scanf("%d", &choice);
                withdraw(&a[choice]);
                break;
            case 4:
                printf("\nExiting program...\n");
                break;
            default:
                printf("\nInvalid choice!\n");
        }
    } while (choice!= 4);
}