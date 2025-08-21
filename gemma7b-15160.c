//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

struct bank_record {
    char name[50];
    int account_number;
    double balance;
    struct bank_record* next;
};

void insert_record(struct bank_record** head) {
    struct bank_record* new_record = (struct bank_record*)malloc(sizeof(struct bank_record));
    printf("Enter name: ");
    scanf("%s", new_record->name);
    printf("Enter account number: ");
    scanf("%d", &new_record->account_number);
    printf("Enter balance: ");
    scanf("%lf", &new_record->balance);
    new_record->next = NULL;

    if (*head == NULL) {
        *head = new_record;
    } else {
        (*head)->next = new_record;
    }
}

void search_record(struct bank_record* head, int account_number) {
    while (head) {
        if (head->account_number == account_number) {
            printf("Name: %s\n", head->name);
            printf("Account number: %d\n", head->account_number);
            printf("Balance: %.2lf\n", head->balance);
            return;
        }
        head = head->next;
    }

    printf("No record found for account number: %d\n", account_number);
}

void update_record(struct bank_record* head, int account_number, double new_balance) {
    while (head) {
        if (head->account_number == account_number) {
            head->balance = new_balance;
            printf("Balance updated to: %.2lf\n", head->balance);
            return;
        }
        head = head->next;
    }

    printf("No record found for account number: %d\n", account_number);
}

void delete_record(struct bank_record* head, int account_number) {
    struct bank_record* previous = NULL;
    struct bank_record* current = head;

    while (current) {
        if (current->account_number == account_number) {
            if (previous) {
                previous->next = current->next;
            } else {
                head = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }

    printf("No record found for account number: %d\n", account_number);
}

int main() {
    struct bank_record* head = NULL;

    printf("Enter 1 to insert a new record, 2 to search a record, 3 to update a record, or 4 to delete a record: ");
    int choice = scanf("%d");

    switch (choice) {
        case 1:
            insert_record(&head);
            break;
        case 2:
            search_record(head, scanf("Enter account number: "));
            break;
        case 3:
            update_record(head, scanf("Enter account number: "), scanf("Enter new balance: "));
            break;
        case 4:
            delete_record(head, scanf("Enter account number: "));
            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}