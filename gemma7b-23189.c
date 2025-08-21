//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct bank_record {
    char name[50];
    int account_no;
    double balance;
    struct bank_record *next;
};

void insert_record(struct bank_record **head) {
    struct bank_record *new_record = (struct bank_record *)malloc(sizeof(struct bank_record));
    printf("Enter name: ");
    scanf("%s", new_record->name);
    printf("Enter account number: ");
    scanf("%d", &new_record->account_no);
    printf("Enter balance: ");
    scanf("%lf", &new_record->balance);
    new_record->next = NULL;

    if (*head == NULL) {
        *head = new_record;
    } else {
        (*head)->next = new_record;
    }
}

void search_record(struct bank_record *head, int account_no) {
    struct bank_record *current = head;

    while (current) {
        if (current->account_no == account_no) {
            printf("Name: %s\n", current->name);
            printf("Account Number: %d\n", current->account_no);
            printf("Balance: %lf\n", current->balance);
            break;
        }
        current = current->next;
    }

    if (current == NULL) {
        printf("No record found for account number: %d\n", account_no);
    }
}

int main() {
    struct bank_record *head = NULL;

    while (1) {
        printf("1. Insert Record\n");
        printf("2. Search Record\n");
        printf("Enter choice: ");
        int choice = scanf("%d");

        switch (choice) {
            case 1:
                insert_record(&head);
                break;
            case 2:
                search_record(head, scanf("%d"));
                break;
            default:
                exit(0);
        }
    }

    return 0;
}