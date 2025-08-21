//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} Record;

void initialize_database(Record *records) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        records[i].name[0] = '\0';
        records[i].phone[0] = '\0';
    }
}

void add_record(Record *records, char *name, char *phone) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (records[i].name[0] == '\0') {
            strcpy(records[i].name, name);
            strcpy(records[i].phone, phone);
            return;
        }
    }
    printf("Error: Database is full.\n");
}

void search_record(Record *records, char *name) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(records[i].name, name) == 0) {
            printf("Name: %s\nPhone: %s\n", records[i].name, records[i].phone);
            return;
        }
    }
    printf("Record not found.\n");
}

int main() {
    Record database[MAX_RECORDS];
    initialize_database(database);

    char choice;
    do {
        printf("\nDatabase Menu:\n");
        printf("1. Add Record\n2. Search Record\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1': {
                char name[MAX_NAME_LEN], phone[MAX_PHONE_LEN];
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter phone number: ");
                scanf("%s", phone);
                add_record(database, name, phone);
                break;
            }
            case '2': {
                char name[MAX_NAME_LEN];
                printf("Enter name to search: ");
                scanf("%s", name);
                search_record(database, name);
                break;
            }
            case '3':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= '3');

    return 0;
}