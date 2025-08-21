//Falcon-180B DATASET v1.0 Category: System event logger ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 64
#define HASH_SIZE 16

// Hash function
unsigned int hash(char* key) {
    unsigned int hash = 0;
    int i = 0;

    while (key[i]) {
        hash = (hash * 31) ^ key[i];
        i++;
    }

    return hash % HASH_SIZE;
}

// Event struct
typedef struct {
    char message[EVENT_SIZE];
    time_t timestamp;
} Event;

// Linked list node struct
typedef struct node {
    Event event;
    struct node* next;
} Node;

// Hash table struct
typedef struct {
    Node* table[HASH_SIZE];
} HashTable;

// Initialize hash table
void initHashTable(HashTable* hashTable) {
    int i;

    for (i = 0; i < HASH_SIZE; i++) {
        hashTable->table[i] = NULL;
    }
}

// Add event to hash table
void addEvent(HashTable* hashTable, char* message) {
    unsigned int index = hash(message);
    Node* newNode = malloc(sizeof(Node));

    if (!newNode) {
        printf("Error: Out of memory\n");
        return;
    }

    newNode->event.message[0] = '\0';
    strncpy(newNode->event.message, message, EVENT_SIZE - 1);
    newNode->event.timestamp = time(NULL);
    newNode->next = NULL;

    if (hashTable->table[index] == NULL) {
        hashTable->table[index] = newNode;
    } else {
        Node* currNode = hashTable->table[index];

        while (currNode->next!= NULL) {
            currNode = currNode->next;
        }

        currNode->next = newNode;
    }
}

// Print hash table events
void printHashTable(HashTable* hashTable) {
    int i;
    Node* currNode;

    for (i = 0; i < HASH_SIZE; i++) {
        currNode = hashTable->table[i];

        while (currNode!= NULL) {
            printf("Message: %s\nTimestamp: %ld\n", currNode->event.message, currNode->event.timestamp);
            currNode = currNode->next;
        }
    }
}

// Main function
int main() {
    HashTable hashTable;
    char message[EVENT_SIZE];

    initHashTable(&hashTable);

    while (1) {
        printf("Enter message to log (or press enter to exit): ");
        fgets(message, EVENT_SIZE, stdin);

        if (message[0] == '\n') {
            break;
        }

        addEvent(&hashTable, message);
    }

    printHashTable(&hashTable);

    return 0;
}