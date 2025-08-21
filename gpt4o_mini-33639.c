//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LEN 50
#define ADDRESS_LEN 100
#define HASH_SIZE 10

typedef struct Record {
    int id;
    char name[NAME_LEN];
    char address[ADDRESS_LEN];
    struct Record *next;
} Record;

typedef struct HashTable {
    Record *table[HASH_SIZE];
} HashTable;

// Hash function to determine index for a record based on ID
int hash(int id) {
    return id % HASH_SIZE;
}

// Create a new record
Record *createRecord(int id, const char *name, const char *address) {
    Record *newRecord = (Record *)malloc(sizeof(Record));
    if (newRecord == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    newRecord->id = id;
    strncpy(newRecord->name, name, NAME_LEN);
    strncpy(newRecord->address, address, ADDRESS_LEN);
    newRecord->next = NULL;
    return newRecord;
}

// Initialize the hash table
HashTable *createHashTable() {
    HashTable *hashTable = (HashTable *)malloc(sizeof(HashTable));
    if (hashTable == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    for (int i = 0; i < HASH_SIZE; i++) {
        hashTable->table[i] = NULL;
    }
    return hashTable;
}

// Add record to hash table
void addRecord(HashTable *hashTable, int id, const char *name, const char *address) {
    Record *newRecord = createRecord(id, name, address);
    int index = hash(id);
    newRecord->next = hashTable->table[index];
    hashTable->table[index] = newRecord;
}

// Search for a record by ID
Record *searchRecord(HashTable *hashTable, int id) {
    int index = hash(id);
    Record *current = hashTable->table[index];
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Display all records in the hash table
void displayRecords(HashTable *hashTable) {
    for (int i = 0; i < HASH_SIZE; i++) {
        Record *current = hashTable->table[i];
        while (current != NULL) {
            printf("ID: %d, Name: %s, Address: %s\n", current->id, current->name, current->address);
            current = current->next;
        }
    }
}

// Free memory allocated for hash table and its records
void freeHashTable(HashTable *hashTable) {
    for (int i = 0; i < HASH_SIZE; i++) {
        Record *current = hashTable->table[i];
        while (current != NULL) {
            Record *temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(hashTable);
}

int main() {
    HashTable *hashTable = createHashTable();
    int choice, id;
    char name[NAME_LEN], address[ADDRESS_LEN];

    while (1) {
        printf("1. Add Record\n");
        printf("2. Search Record\n");
        printf("3. Display Records\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter ID: ");
                scanf("%d", &id);
                printf("Enter Name: ");
                scanf("%s", name);
                printf("Enter Address: ");
                scanf("%s", address);
                addRecord(hashTable, id, name, address);
                break;
            case 2:
                printf("Enter ID to search: ");
                scanf("%d", &id);
                Record *record = searchRecord(hashTable, id);
                if (record) {
                    printf("Record Found: ID: %d, Name: %s, Address: %s\n", record->id, record->name, record->address);
                } else {
                    printf("Record not found.\n");
                }
                break;
            case 3:
                displayRecords(hashTable);
                break;
            case 4:
                freeHashTable(hashTable);
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}