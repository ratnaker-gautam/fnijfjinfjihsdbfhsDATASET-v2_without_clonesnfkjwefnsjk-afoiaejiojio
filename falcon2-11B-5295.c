//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: funny
#include <stdio.h>
#include <string.h>

struct bank_record {
    int account_no;
    char name[50];
    float balance;
};

void add_record(struct bank_record *records, int num_records, int account_no, char name[50], float balance) {
    int i;

    for (i = 0; i < num_records; i++) {
        if (records[i].account_no == account_no) {
            strcpy(records[i].name, name);
            records[i].balance = balance;
            printf("Record for account %d with name %s and balance %.2f updated\n", account_no, records[i].name, records[i].balance);
            return;
        }
    }

    struct bank_record temp = {account_no, name, balance};
    records[num_records] = temp;
    num_records++;
    printf("Record for account %d with name %s and balance %.2f added\n", account_no, name, balance);
}

void delete_record(struct bank_record *records, int num_records, int account_no) {
    int i;

    for (i = 0; i < num_records; i++) {
        if (records[i].account_no == account_no) {
            for (int j = i; j < num_records - 1; j++) {
                records[j] = records[j + 1];
            }
            num_records--;
            printf("Record for account %d deleted\n", account_no);
            return;
        }
    }

    printf("Record for account %d not found\n", account_no);
}

int main() {
    struct bank_record records[100];
    int num_records = 0;

    add_record(records, num_records, 1234, "John Doe", 1000.00);
    add_record(records, num_records, 5678, "Jane Smith", 500.00);
    add_record(records, num_records, 9012, "Bob Johnson", 200.00);
    delete_record(records, num_records, 5678);

    printf("Banking records: ");
    for (int i = 0; i < num_records; i++) {
        printf("%d - %s - %.2f\n", records[i].account_no, records[i].name, records[i].balance);
    }

    return 0;
}