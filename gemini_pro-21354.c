//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records that can be stored
#define MAX_RECORDS 100

// Define the structure of a bank record
typedef struct {
    char name[30];
    char address[50];
    int account_number;
    float balance;
} bank_record;

// Create an array of bank records
bank_record records[MAX_RECORDS];

// Initialize the number of records to 0
int num_records = 0;

// Function to add a new record to the array
void add_record(char *name, char *address, int account_number, float balance) {
    // Check if the array is full
    if (num_records == MAX_RECORDS) {
        printf("Error: The array is full.\n");
        return;
    }

    // Add the new record to the array
    strcpy(records[num_records].name, name);
    strcpy(records[num_records].address, address);
    records[num_records].account_number = account_number;
    records[num_records].balance = balance;

    // Increment the number of records
    num_records++;
}

// Function to print the records in the array
void print_records() {
    // Iterate over the array and print each record
    for (int i = 0; i < num_records; i++) {
        printf("Record %d:\n", i + 1);
        printf("Name: %s\n", records[i].name);
        printf("Address: %s\n", records[i].address);
        printf("Account Number: %d\n", records[i].account_number);
        printf("Balance: %.2f\n\n", records[i].balance);
    }
}

// Function to search for a record by account number
bank_record *search_record(int account_number) {
    // Iterate over the array and search for the record
    for (int i = 0; i < num_records; i++) {
        if (records[i].account_number == account_number) {
            // Return the record if found
            return &records[i];
        }
    }

    // Return NULL if the record is not found
    return NULL;
}

// Function to update a record by account number
void update_record(int account_number, char *name, char *address, float balance) {
    // Search for the record by account number
    bank_record *record = search_record(account_number);

    // If the record is not found, print an error message
    if (record == NULL) {
        printf("Error: The record was not found.\n");
        return;
    }

    // Update the record
    strcpy(record->name, name);
    strcpy(record->address, address);
    record->balance = balance;
}

// Function to delete a record by account number
void delete_record(int account_number) {
    // Search for the record by account number
    bank_record *record = search_record(account_number);

    // If the record is not found, print an error message
    if (record == NULL) {
        printf("Error: The record was not found.\n");
        return;
    }

    // Delete the record by shifting the remaining records down
    for (int i = record - records; i < num_records - 1; i++) {
        records[i] = records[i + 1];
    }

    // Decrement the number of records
    num_records--;
}

// Main function
int main() {
    // Add some records to the array
    add_record("John Doe", "123 Main Street", 12345, 1000.00);
    add_record("Jane Doe", "456 Elm Street", 67890, 2000.00);
    add_record("John Smith", "789 Oak Street", 112233, 3000.00);

    // Print the records in the array
    print_records();

    // Search for a record by account number
    bank_record *record = search_record(12345);

    // If the record is found, print the record
    if (record != NULL) {
        printf("Record found:\n");
        printf("Name: %s\n", record->name);
        printf("Address: %s\n", record->address);
        printf("Account Number: %d\n", record->account_number);
        printf("Balance: %.2f\n", record->balance);
    } else {
        printf("Error: The record was not found.\n");
    }

    // Update the record
    update_record(12345, "John Doe", "123 Main Street, Anytown, CA 12345", 1000.00);

    // Print the updated record
    printf("\nUpdated record:\n");
    record = search_record(12345);
    if (record != NULL) {
        printf("Name: %s\n", record->name);
        printf("Address: %s\n", record->address);
        printf("Account Number: %d\n", record->account_number);
        printf("Balance: %.2f\n", record->balance);
    }

    // Delete the record
    delete_record(12345);

    // Print the remaining records
    printf("\nRemaining records:\n");
    print_records();

    return 0;
}