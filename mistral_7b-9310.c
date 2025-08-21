//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_ITEMS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    float balance;
} Account;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Account accounts[MAX_ITEMS];
    int num_accounts;
} Person;

Person Romeo, Juliet;

void createAccount(Account *account, char *name, float initial_balance) {
    strcpy(account->name, name);
    account->balance = initial_balance;
}

void addAccountToPerson(Person *person, Account account) {
    if (person->num_accounts < MAX_ITEMS) {
        person->accounts[person->num_accounts] = account;
        person->num_accounts++;
    } else {
        printf("Error: Maximum number of accounts reached.\n");
    }
}

void printAccounts(const Person *person) {
    for (int i = 0; i < person->num_accounts; i++) {
        printf("%s: %.2f\n", person->accounts[i].name, person->accounts[i].balance);
    }
}

int main() {
    createAccount(&Romeo.accounts[0], "Mercantile", 10000.0);
    createAccount(&Romeo.accounts[1], "Bank of Capulet", 20000.0);

    createAccount(&Juliet.accounts[0], "Apothecary", 5000.0);
    createAccount(&Juliet.accounts[1], "Nurse's purse", 200.0);

    addAccountToPerson(&Romeo, (Account){"Juliet's dowry", 0.0});
    addAccountToPerson(&Juliet, (Account){"Romeo's sword", 0.0});

    printf("\nRomeo's Accounts:\n");
    printAccounts(&Romeo);

    printf("\nJuliet's Accounts:\n");
    printAccounts(&Juliet);

    Romeo.accounts[2].balance += 15000.0; // Romeo receives a gift from Capulet
    Juliet.accounts[0].balance += 1000.0;  // Juliet receives a gift from Nurse

    printf("\nUpdated Accounts:\n");
    printAccounts(&Romeo);
    printAccounts(&Juliet);

    return 0;
}