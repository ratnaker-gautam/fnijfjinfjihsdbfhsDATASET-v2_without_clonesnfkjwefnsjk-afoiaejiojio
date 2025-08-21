//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORD_LENGTH 100
#define TABLE_SIZE 5

typedef struct Record {
    int id;
    char name[MAX_RECORD_LENGTH];
    struct Record* next;
} Record;

typedef struct HashNode {
    struct Record* record;
    struct HashNode* next;
} HashNode;

HashNode* indexTable[TABLE_SIZE];

unsigned int hash(int id) {
    return id % TABLE_SIZE;
}

void initIndexTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        indexTable[i] = NULL;
    }
}

void addToIndex(Record* record) {
    unsigned int idx = hash(record->id);
    HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));
    newNode->record = record;
    newNode->next = indexTable[idx];
    indexTable[idx] = newNode;
}

Record* findByIndex(int id) {
    unsigned int idx = hash(id);
    HashNode* current = indexTable[idx];
    while (current != NULL) {
        if (current->record->id == id) {
            return current->record;
        }
        current = current->next;
    }
    return NULL;
}

void addRecord(Record** head) {
    Record* newRecord = (Record*)malloc(sizeof(Record));
    printf("Enter ID: ");
    scanf("%d", &newRecord->id);
    printf("Enter Name: ");
    scanf("%s", newRecord->name);
    newRecord->next = *head;
    *head = newRecord;

    addToIndex(newRecord);
    printf("Record added.\n");
}

void displayRecords(Record* head) {
    Record* current = head;
    printf("Records in Database:\n");
    while (current != NULL) {
        printf("ID: %d, Name: %s\n", current->id, current->name);
        current = current->next;
    }
}

void searchRecord() {
    int id;
    printf("Enter ID to search: ");
    scanf("%d", &id);
    Record* record = findByIndex(id);
    if (record) {
        printf("Record found - ID: %d, Name: %s\n", record->id, record->name);
    } else {
        printf("Record not found.\n");
    }
}

int main() {
    Record* head = NULL;
    int choice;
    initIndexTable();
    
    do {
        printf("\nMenu:\n");
        printf("1. Add Record\n");
        printf("2. Display Records\n");
        printf("3. Search Record\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addRecord(&head);
                break;
            case 2:
                displayRecords(head);
                break;
            case 3:
                searchRecord();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid option. Try again.\n");
        }
    } while (choice != 4);

    // Free memory (not shown for simplicity)
    return 0;
}