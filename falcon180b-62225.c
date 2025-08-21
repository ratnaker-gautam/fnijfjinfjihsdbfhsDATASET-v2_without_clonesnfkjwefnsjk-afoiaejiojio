//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LEN 50
#define MAX_ACCOUNT_NUM_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char account_number[MAX_ACCOUNT_NUM_LEN];
    float balance;
} BankRecord;

BankRecord records[MAX_RECORDS];
int num_records = 0;

void add_record(char* name, char* account_number, float balance) {
    if (num_records >= MAX_RECORDS) {
        printf("Error: Maximum number of records reached.\n");
        return;
    }

    strcpy(records[num_records].name, name);
    strcpy(records[num_records].account_number, account_number);
    records[num_records].balance = balance;
    num_records++;
}

void display_records() {
    printf("Name\tAccount Number\tBalance\n");
    for (int i = 0; i < num_records; i++) {
        printf("%s\t%s\t%.2f\n", records[i].name, records[i].account_number, records[i].balance);
    }
}

void search_record(char* name) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(records[i].name, name) == 0) {
            printf("Name: %s\n", records[i].name);
            printf("Account Number: %s\n", records[i].account_number);
            printf("Balance: %.2f\n", records[i].balance);
        }
    }
}

void deposit(char* name, char* account_number, float amount) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(records[i].name, name) == 0 && strcmp(records[i].account_number, account_number) == 0) {
            records[i].balance += amount;
            printf("Deposit successful.\n");
            return;
        }
    }
    printf("Account not found.\n");
}

void withdraw(char* name, char* account_number, float amount) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(records[i].name, name) == 0 && strcmp(records[i].account_number, account_number) == 0) {
            if (records[i].balance >= amount) {
                records[i].balance -= amount;
                printf("Withdrawal successful.\n");
            } else {
                printf("Insufficient balance.\n");
            }
            return;
        }
    }
    printf("Account not found.\n");
}

int main() {
    add_record("John Doe", "1234567890", 1000.00);
    add_record("Jane Smith", "0987654321", 500.00);

    display_records();

    search_record("John Doe");
    search_record("Jane Smith");

    deposit("John Doe", "1234567890", 200.00);
    withdraw("Jane Smith", "0987654321", 50.00);

    display_records();

    return 0;
}