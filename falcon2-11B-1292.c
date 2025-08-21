//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct bank_record {
    char name[20];
    char account_number[10];
    double balance;
};

void display_bank_records(struct bank_record *records, int count) {
    for (int i = 0; i < count; i++) {
        printf("Name: %s\n", records[i].name);
        printf("Account Number: %s\n", records[i].account_number);
        printf("Balance: %.2f\n", records[i].balance);
        printf("\n");
    }
}

void add_bank_record(struct bank_record *records, int count, char *name, char *account_number, double balance) {
    struct bank_record new_record = {.name = name,.account_number = account_number,.balance = balance };
    records[count] = new_record;
    count++;
}

void delete_bank_record(struct bank_record *records, int count, char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(records[i].name, name) == 0) {
            for (int j = i; j < count - 1; j++) {
                records[j] = records[j + 1];
            }
            count--;
            break;
        }
    }
}

int main() {
    struct bank_record records[100];
    int count = 0;

    add_bank_record(records, count, "John Doe", "123456789", 1000.00);
    add_bank_record(records, count, "Jane Smith", "987654321", 2000.00);
    add_bank_record(records, count, "Bob Johnson", "654321987", 3000.00);

    display_bank_records(records, count);

    printf("Enter name to delete: ");
    char name[20];
    fgets(name, sizeof(name), stdin);

    delete_bank_record(records, count, name);

    display_bank_records(records, count);

    return 0;
}