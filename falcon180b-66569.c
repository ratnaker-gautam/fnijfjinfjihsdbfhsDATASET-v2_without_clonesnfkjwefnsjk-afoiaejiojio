//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[50];
    double balance;
    double interest_rate;
    int term;
} Account;

void create_account(Account* account, char* name, double balance, double interest_rate, int term) {
    strcpy(account->name, name);
    account->balance = balance;
    account->interest_rate = interest_rate;
    account->term = term;
}

void display_account(Account account) {
    printf("Account Name: %s\n", account.name);
    printf("Account Balance: $%.2f\n", account.balance);
    printf("Interest Rate: %.2f%%\n", account.interest_rate * 100);
    printf("Term: %d years\n", account.term);
}

void calculate_interest(Account* account) {
    account->balance += (account->balance * account->interest_rate / 100);
}

int main() {
    Account my_account;
    create_account(&my_account, "My Romantic Savings", 1000, 5.5, 5);

    int choice;
    do {
        printf("\n*** Personal Finance Planner ***\n");
        printf("1. Display Account Information\n");
        printf("2. Calculate Interest\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                display_account(my_account);
                break;
            case 2:
                calculate_interest(&my_account);
                display_account(my_account);
                break;
            case 3:
                printf("\nThank you for using our Personal Finance Planner.\n");
                break;
            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    } while(choice!= 3);

    return 0;
}