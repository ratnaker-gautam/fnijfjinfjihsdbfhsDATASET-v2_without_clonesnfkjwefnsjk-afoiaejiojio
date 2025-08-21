//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_RECORDS 10

typedef struct Record {
    char name[20];
    int account_number;
    double balance;
} Record;

Record records[MAX_RECORDS];

void add_record(char *name, int account_number, double balance) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].account_number == 0) {
            strcpy(records[i].name, name);
            records[i].account_number = account_number;
            records[i].balance = balance;
            return;
        }
    }

    printf("Error: Record limit reached.\n");
}

void search_record(int account_number) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].account_number == account_number) {
            printf("Name: %s\n", records[i].name);
            printf("Account Number: %d\n", records[i].account_number);
            printf("Balance: %.2lf\n", records[i].balance);
            return;
        }
    }

    printf("Record not found.\n");
}

int main() {
    add_record("John Doe", 123456, 1000.0);
    add_record("Jane Doe", 654321, 2000.0);
    add_record("Mike Smith", 987652, 3000.0);

    search_record(123456);
    search_record(654321);

    return 0;
}