//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000

struct record {
    int account_number;
    char name[50];
    double balance;
};

struct record bank[MAX_RECORDS];
int num_records = 0;

void add_record(int account_number, char* name, double balance) {
    if (num_records >= MAX_RECORDS) {
        printf("Error: Bank is full.\n");
        return;
    }
    strcpy(bank[num_records].name, name);
    bank[num_records].account_number = account_number;
    bank[num_records].balance = balance;
    num_records++;
}

void deposit(int account_number, double amount) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (bank[i].account_number == account_number) {
            bank[i].balance += amount;
            printf("Deposit successful.\n");
            break;
        }
    }
}

void withdraw(int account_number, double amount) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (bank[i].account_number == account_number) {
            if (bank[i].balance >= amount) {
                bank[i].balance -= amount;
                printf("Withdrawal successful.\n");
            } else {
                printf("Insufficient funds.\n");
            }
            break;
        }
    }
}

void check_balance(int account_number) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (bank[i].account_number == account_number) {
            printf("Current balance: $%.2f\n", bank[i].balance);
            break;
        }
    }
}

int main() {
    // Add some records
    add_record(1, "John Doe", 1000.00);
    add_record(2, "Jane Smith", 500.00);

    // Perform some transactions
    deposit(1, 200.00);
    withdraw(2, 50.00);

    // Check balances
    check_balance(1);
    check_balance(2);

    return 0;
}