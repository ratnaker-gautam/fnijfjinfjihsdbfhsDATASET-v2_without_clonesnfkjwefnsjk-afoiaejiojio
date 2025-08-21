//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store bank record data
typedef struct BankRecord {
    char name[50];
    int account_number;
    double balance;
    struct BankRecord* next;
} BankRecord;

// Function to insert a new bank record at the end
void insert_record(BankRecord** head) {
    BankRecord* new_record = (BankRecord*)malloc(sizeof(BankRecord));
    new_record->next = NULL;

    // Get the name, account number, and balance from the user
    printf("Enter name: ");
    scanf("%s", new_record->name);

    printf("Enter account number: ");
    scanf("%d", &new_record->account_number);

    printf("Enter balance: ");
    scanf("%lf", &new_record->balance);

    // If the head of the list is NULL, then make the new record the first record
    if (*head == NULL) {
        *head = new_record;
    } else {
        (*head)->next = new_record;
    }
}

// Function to search for a bank record
void search_record(BankRecord* head) {
    // Get the account number from the user
    int account_number;
    printf("Enter account number: ");
    scanf("%d", &account_number);

    // Traverse the list to find the record
    BankRecord* current_record = head;
    while (current_record) {
        if (current_record->account_number == account_number) {
            // Print the record details
            printf("Name: %s\n", current_record->name);
            printf("Account Number: %d\n", current_record->account_number);
            printf("Balance: %.2lf\n", current_record->balance);
            break;
        } else {
            current_record = current_record->next;
        }
    }

    // If the record is not found, print an error message
    if (current_record == NULL) {
        printf("Record not found.\n");
    }
}

// Function to update a bank record
void update_record(BankRecord* head) {
    // Get the account number from the user
    int account_number;
    printf("Enter account number: ");
    scanf("%d", &account_number);

    // Traverse the list to find the record
    BankRecord* current_record = head;
    while (current_record) {
        if (current_record->account_number == account_number) {
            // Get the new balance from the user
            double new_balance;
            printf("Enter new balance: ");
            scanf("%lf", &new_balance);

            // Update the record balance
            current_record->balance = new_balance;

            // Print the updated record details
            printf("Name: %s\n", current_record->name);
            printf("Account Number: %d\n", current_record->account_number);
            printf("Balance: %.2lf\n", current_record->balance);
            break;
        } else {
            current_record = current_record->next;
        }
    }

    // If the record is not found, print an error message
    if (current_record == NULL) {
        printf("Record not found.\n");
    }
}

// Function to delete a bank record
void delete_record(BankRecord* head) {
    // Get the account number from the user
    int account_number;
    printf("Enter account number: ");
    scanf("%d", &account_number);

    // Traverse the list to find the record
    BankRecord* current_record = head;
    BankRecord* previous_record = NULL;
    while (current_record) {
        if (current_record->account_number == account_number) {
            // If the previous record is not NULL, then update the previous record to point to the current record
            if (previous_record) {
                previous_record->next = current_record->next;
            } else {
                head = current_record->next;
            }

            // Free the memory allocated for the current record
            free(current_record);

            // Print the updated list
            printf("List of bank records:\n");
            print_records(head);

            break;
        } else {
            previous_record = current_record;
            current_record = current_record->next;
        }
    }

    // If the record is not found, print an error message
    if (current_record == NULL) {
        printf("Record not found.\n");
    }
}

// Function to print all bank records
void print_records(BankRecord* head) {
    // Traverse the list and print each record
    BankRecord* current_record = head;
    while (current_record) {
        printf("Name: %s\n", current_record->name);
        printf("Account Number: %d\n", current_record->account_number);
        printf("Balance: %.2lf\n", current_record->balance);
        printf("\n");
        current_record = current_record->next;
    }
}

int main() {
    // Create a head of the linked list
    BankRecord* head = NULL;

    // Insert some sample records
    insert_record(&head);
    insert_record(&head);
    insert_record(&head);

    // Print the records
    print_records(head);

    // Search for a record
    search_record(head);

    // Update a record
    update_record(head);

    // Delete a record
    delete_record(head);

    return 0;
}