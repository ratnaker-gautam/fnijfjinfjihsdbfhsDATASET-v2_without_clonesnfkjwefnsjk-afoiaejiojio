//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Per Ada Lovelace's style, let us define our data structures
typedef struct {
    char name[50];
    float balance;
} Customer;

typedef struct {
    int accountNumber;
    Customer customer;
} BankRecord;

// Function to create a new bank record
BankRecord newBankRecord(int accountNumber, const char* name, float initialBalance) {
    BankRecord newRecord;
    strcpy(newRecord.customer.name, name);
    newRecord.customer.balance = initialBalance;
    newRecord.accountNumber = accountNumber;
    return newRecord;
}

// Function to display a bank record
void displayBankRecord(const BankRecord* record) {
    printf("Account Number: %d\n", record->accountNumber);
    printf("Customer Name: %s\n", record->customer.name);
    printf("Current Balance: %.2f\n", record->customer.balance);
}

// Function to deposit money into a bank record
void depositMoney(BankRecord* record, float amount) {
    record->customer.balance += amount;
}

// Function to withdraw money from a bank record
void withdrawMoney(BankRecord* record, float amount) {
    if (record->customer.balance >= amount) {
        record->customer.balance -= amount;
    } else {
        printf("Insufficient funds.\n");
    }
}

// Function to add a new bank record to an array
void addBankRecord(BankRecord array[], int size, int index, BankRecord newRecord) {
    if (index >= 0 && index < size) {
        array[index] = newRecord;
    } else {
        printf("Invalid index.\n");
    }
}

int main() {
    const int NUM_RECORDS = 5;
    BankRecord array[NUM_RECORDS];

    // Per Ada Lovelace's style, let us create some bank records
    BankRecord johnDoe = newBankRecord(12345, "John Doe", 1000.00);
    BankRecord janeDoe = newBankRecord(67890, "Jane Doe", 500.00);

    // Display the bank records
    printf("John Doe's Record:\n");
    displayBankRecord(&johnDoe);

    printf("\nJane Doe's Record:\n");
    displayBankRecord(&janeDoe);

    // Deposit money into John Doe's account
    depositMoney(&johnDoe, 200.00);

    // Withdraw money from Jane Doe's account
    withdrawMoney(&janeDoe, 150.00);

    // Add a new bank record to the array
    BankRecord newCustomer = newBankRecord(98765, "New Customer", 0.00);
    addBankRecord(array, NUM_RECORDS, 4, newCustomer);

    // Display all bank records in the array
    for (int i = 0; i < NUM_RECORDS; i++) {
        printf("\nBank Record %d:\n", i + 1);
        displayBankRecord(&array[i]);
    }

    return 0;
}