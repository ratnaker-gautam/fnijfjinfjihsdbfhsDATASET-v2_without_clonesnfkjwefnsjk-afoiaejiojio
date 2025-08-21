//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define MAX_RECORDS 10

typedef struct Record {
    char name[20];
    int account_number;
    double balance;
} Record;

Record records[MAX_RECORDS];

void display_records() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].balance > 0) {
            printf("Name: %s, Account Number: %d, Balance: %.2lf\n", records[i].name, records[i].account_number, records[i].balance);
        }
    }
}

void create_record(char *name, int account_number, double balance) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].balance == 0) {
            strcpy(records[i].name, name);
            records[i].account_number = account_number;
            records[i].balance = balance;
            return;
        }
    }

    printf("Error: No space for new record.\n");
}

void deposit(int account_number, double amount) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].account_number == account_number) {
            records[i].balance += amount;
            printf("Deposit successful.\n");
            return;
        }
    }

    printf("Error: Account not found.\n");
}

void withdraw(int account_number, double amount) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].account_number == account_number) {
            if (amount <= records[i].balance) {
                records[i].balance -= amount;
                printf("Withdrawal successful.\n");
                return;
            } else {
                printf("Error: Insufficient funds.\n");
            }
        }
    }

    printf("Error: Account not found.\n");
}

int main() {
    create_record("John Doe", 123456, 1000.0);
    create_record("Jane Doe", 654321, 500.0);
    deposit(123456, 200.0);
    withdraw(654321, 100.0);
    display_records();

    return 0;
}