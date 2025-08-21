//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RECORDS 100

typedef struct Record {
    char name[50];
    char account_number[20];
    int account_balance;
    time_t timestamp;
} Record;

Record records[MAX_RECORDS];

void add_record(char *name, char *account_number, int account_balance) {
    time_t timestamp = time(NULL);

    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].account_number[0] == '\0') {
            strcpy(records[i].name, name);
            strcpy(records[i].account_number, account_number);
            records[i].account_balance = account_balance;
            records[i].timestamp = timestamp;
            return;
        }
    }

    printf("Error: No space for new record.\n");
}

void print_records() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].account_number[0] != '\0') {
            printf("Name: %s\n", records[i].name);
            printf("Account Number: %s\n", records[i].account_number);
            printf("Account Balance: %d\n", records[i].account_balance);
            printf("Timestamp: %s\n", ctime(records[i].timestamp));
            printf("\n");
        }
    }
}

int main() {
    add_record("John Doe", "123456", 1000);
    add_record("Jane Doe", "654932", 2000);
    print_records();

    return 0;
}