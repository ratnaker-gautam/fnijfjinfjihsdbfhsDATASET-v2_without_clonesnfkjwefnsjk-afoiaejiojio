//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_NAME_LENGTH 50
#define MAX_TRANSACTION_LENGTH 80

typedef struct {
    char name[MAX_NAME_LENGTH];
    int account_number;
    float balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    float amount;
    char description[MAX_TRANSACTION_LENGTH];
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_ACCOUNTS];

int num_accounts = 0;
int num_transactions = 0;

void create_account(char* name, int account_number) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].account_number = account_number;
    accounts[num_accounts].balance = 0.0;
    num_accounts++;
}

int find_account(int account_number) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            return i;
        }
    }
    return -1;
}

void deposit(int account_number, float amount) {
    int index = find_account(account_number);
    if (index!= -1) {
        accounts[index].balance += amount;
    }
}

void withdraw(int account_number, float amount) {
    int index = find_account(account_number);
    if (index!= -1 && accounts[index].balance >= amount) {
        accounts[index].balance -= amount;
    }
}

void transfer(int from_account_number, int to_account_number, float amount) {
    int from_index = find_account(from_account_number);
    int to_index = find_account(to_account_number);
    if (from_index!= -1 && to_index!= -1 && accounts[from_index].balance >= amount) {
        accounts[from_index].balance -= amount;
        accounts[to_index].balance += amount;
        strcpy(transactions[num_transactions].description, "Transfer from account ");
        sprintf(&transactions[num_transactions].description[22], "%d to account %d", from_account_number, to_account_number);
        transactions[num_transactions].account_number_from = from_account_number;
        transactions[num_transactions].account_number_to = to_account_number;
        transactions[num_transactions].amount = amount;
        num_transactions++;
    }
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%d. %s - Balance: $%.2f\n", i+1, accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%d. %s\n", i+1, transactions[i].description);
    }
}

int main() {
    create_account("John Doe", 12345);
    create_account("Jane Smith", 67890);

    deposit(12345, 1000.00);
    withdraw(67890, 200.00);

    transfer(12345, 67890, 500.00);

    print_accounts();
    print_transactions();

    return 0;
}