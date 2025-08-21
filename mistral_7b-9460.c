//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100

typedef struct {
    int account_number;
    char name[50];
    float balance;
} Record;

Record records[MAX_RECORDS];
int num_records = 0;

void add_record() {
    if (num_records >= MAX_RECORDS) {
        printf("Error: Maximum number of records reached.\n");
        return;
    }

    printf("Enter account number: ");
    scanf("%d", &records[num_records].account_number);

    printf("Enter name: ");
    scanf("%s", records[num_records].name);

    printf("Enter balance: ");
    scanf("%f", &records[num_records].balance);

    num_records++;
}

void display_records() {
    if (num_records == 0) {
        printf("Error: No records found.\n");
        return;
    }

    printf("\nAccount Number\tName\tBalance\n");

    for (int i = 0; i < num_records; i++) {
        printf("%d\t%s\t%.2f\n", records[i].account_number, records[i].name, records[i].balance);
    }
}

void search_record() {
    int account_number;
    int found = 0;

    printf("Enter account number to search: ");
    scanf("%d", &account_number);

    for (int i = 0; i < num_records; i++) {
        if (records[i].account_number == account_number) {
            printf("\nAccount Number\tName\tBalance\n");
            printf("%d\t%s\t%.2f\n", records[i].account_number, records[i].name, records[i].balance);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Error: Record not found.\n");
    }
}

int main() {
    int choice;

    while (1) {
        printf("\nBanking Record System\n");
        printf("1. Add Record\n2. Display Records\n3. Search Record\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_record();
                break;
            case 2:
                display_records();
                break;
            case 3:
                search_record();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}