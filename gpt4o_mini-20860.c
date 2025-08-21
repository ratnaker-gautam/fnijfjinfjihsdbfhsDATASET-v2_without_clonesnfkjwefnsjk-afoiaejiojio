//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50
#define HASH_SIZE 10

typedef struct Entry {
    int id;
    char name[NAME_LENGTH];
} Entry;

typedef struct HashNode {
    Entry entry;
    struct HashNode* next;
} HashNode;

typedef struct HashTable {
    HashNode* table[HASH_SIZE];
} HashTable;

void initializeHashTable(HashTable* hashTable) {
    for (int i = 0; i < HASH_SIZE; i++) {
        hashTable->table[i] = NULL;
    }
}

int hashFunction(int id) {
    return id % HASH_SIZE;
}

void insertEntry(HashTable* hashTable, Entry entry) {
    int hashIndex = hashFunction(entry.id);
    
    HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));
    newNode->entry = entry;
    newNode->next = hashTable->table[hashIndex];
    hashTable->table[hashIndex] = newNode;
}

Entry* searchEntry(HashTable* hashTable, int id) {
    int hashIndex = hashFunction(id);
    HashNode* currentNode = hashTable->table[hashIndex];

    while (currentNode != NULL) {
        if (currentNode->entry.id == id) {
            return &currentNode->entry;
        }
        currentNode = currentNode->next;
    }
    return NULL;
}

void displayEntries(HashTable* hashTable) {
    printf("Database Entries:\n");
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode* currentNode = hashTable->table[i];
        while (currentNode != NULL) {
            printf("ID: %d, Name: %s\n", currentNode->entry.id, currentNode->entry.name);
            currentNode = currentNode->next;
        }
    }
}

int main() {
    HashTable hashTable;
    initializeHashTable(&hashTable);

    while (1) {
        int choice;
        printf("\n1. Add Entry\n");
        printf("2. Search Entry\n");
        printf("3. Display All Entries\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Entry newEntry;
            printf("Enter ID: ");
            scanf("%d", &newEntry.id);
            printf("Enter Name: ");
            getchar(); // consume newline
            fgets(newEntry.name, NAME_LENGTH, stdin);
            newEntry.name[strcspn(newEntry.name, "\n")] = 0; // remove newline
            insertEntry(&hashTable, newEntry);
        } else if (choice == 2) {
            int id;
            printf("Enter ID to search: ");
            scanf("%d", &id);
            Entry* foundEntry = searchEntry(&hashTable, id);
            if (foundEntry != NULL) {
                printf("Found Entry - ID: %d, Name: %s\n", foundEntry->id, foundEntry->name);
            } else {
                printf("Entry not found.\n");
            }
        } else if (choice == 3) {
            displayEntries(&hashTable);
        } else if (choice == 4) {
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    // Free allocated memory
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode* currentNode = hashTable.table[i];
        while (currentNode != NULL) {
            HashNode* temp = currentNode;
            currentNode = currentNode->next;
            free(temp);
        }
    }

    return 0;
}