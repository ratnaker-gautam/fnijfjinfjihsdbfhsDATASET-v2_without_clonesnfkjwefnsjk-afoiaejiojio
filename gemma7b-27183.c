//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records
#define MAX_RECORDS 10

// Define the record structure
typedef struct Record {
    char name[50];
    int account_number;
    double balance;
} Record;

// Create an array of records
Record records[MAX_RECORDS];

// Function to add a new record
void add_record(char *name, int account_number, double balance) {
    // Iterate over the array to find an empty slot
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].account_number == 0) {
            // Copy the record data into the slot
            strcpy(records[i].name, name);
            records[i].account_number = account_number;
            records[i].balance = balance;
            return;
        }
    }

    // If no empty slot is found, print an error message
    printf("Error: No empty slots in the array.\n");
}

// Function to search for a record
Record *search_record(int account_number) {
    // Iterate over the array to find the record
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].account_number == account_number) {
            return &records[i];
        }
    }

    // If the record is not found, return NULL
    return NULL;
}

// Function to update a record
void update_record(int account_number, double new_balance) {
    // Search for the record
    Record *record = search_record(account_number);

    // If the record is found, update its balance
    if (record) {
        record->balance = new_balance;
    } else {
        // If the record is not found, print an error message
        printf("Error: Record not found.\n");
    }
}

// Function to print all records
void print_records() {
    // Iterate over the array and print each record
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].account_number) {
            printf("Name: %s, Account Number: %d, Balance: %.2lf\n", records[i].name, records[i].account_number, records[i].balance);
        }
    }
}

int main() {
    // Add some sample records
    add_record("John Doe", 123456, 1000.0);
    add_record("Jane Doe", 654321, 2000.0);
    add_record("Peter Pan", 987654, 3000.0);

    // Print all records
    print_records();

    // Update the balance of a record
    update_record(123456, 1500.0);

    // Print all records again after updating the balance
    print_records();

    return 0;
}