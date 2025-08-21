//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LENGTH 20
#define MAX_ADDRESS_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
} Record;

Record records[MAX_RECORDS];

void addRecord(Record newRecord) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].name[0] == '\0') {
            records[i] = newRecord;
            return;
        }
    }
    printf("Database is full, cannot add new record\n");
}

void displayAllRecords() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].name[0] != '\0') {
            printf("Record %d: %s %s\n", i, records[i].name, records[i].address);
        }
    }
}

void displayRecord(int recordId) {
    if (recordId >= 0 && recordId < MAX_RECORDS) {
        if (records[recordId].name[0] != '\0') {
            printf("Record %d: %s %s\n", recordId, records[recordId].name, records[recordId].address);
        } else {
            printf("Record %d is empty\n", recordId);
        }
    } else {
        printf("Invalid record ID\n");
    }
}

void updateRecord(int recordId, Record newRecord) {
    if (recordId >= 0 && recordId < MAX_RECORDS) {
        if (records[recordId].name[0] != '\0') {
            records[recordId] = newRecord;
        } else {
            printf("Record %d is empty, cannot update\n", recordId);
        }
    } else {
        printf("Invalid record ID\n");
    }
}

void deleteRecord(int recordId) {
    if (recordId >= 0 && recordId < MAX_RECORDS) {
        if (records[recordId].name[0] != '\0') {
            records[recordId].name[0] = '\0';
            records[recordId].address[0] = '\0';
        } else {
            printf("Record %d is empty, cannot delete\n", recordId);
        }
    } else {
        printf("Invalid record ID\n");
    }
}

int main() {
    srand(time(NULL));

    // Add some sample records
    for (int i = 0; i < 10; i++) {
        Record newRecord;
        strcpy(newRecord.name, "Name");
        strcpy(newRecord.address, "Address");
        addRecord(newRecord);
    }

    // Display all records
    displayAllRecords();

    // Display record 5
    displayRecord(5);

    // Update record 5
    Record newRecord;
    strcpy(newRecord.name, "New Name");
    strcpy(newRecord.address, "New Address");
    updateRecord(5, newRecord);

    // Display record 5 again
    displayRecord(5);

    // Delete record 5
    deleteRecord(5);

    // Display record 5 again
    displayRecord(5);

    return 0;
}