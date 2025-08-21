//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_KEY_SIZE 1000
#define MAX_VALUE_SIZE 1000000
#define HASH_TABLE_SIZE 1000000

// Node structure for linked list
typedef struct node {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
    struct node* next;
} Node;

// Hash table structure
typedef struct {
    Node* table[HASH_TABLE_SIZE];
} HashTable;

// Function to calculate hash value of a key
int hash(char* key) {
    int hashValue = 0;
    int i = 0;
    while (key[i]!= '\0') {
        hashValue += (int)key[i] * i;
        i++;
    }
    return hashValue % HASH_TABLE_SIZE;
}

// Function to insert a key-value pair into the hash table
void insert(HashTable* hashTable, char* key, char* value) {
    int index = hash(key);
    Node* node = hashTable->table[index];
    while (node!= NULL) {
        if (strcmp(node->key, key) == 0) {
            strcpy(node->value, value);
            return;
        }
        node = node->next;
    }
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->key, key);
    strcpy(newNode->value, value);
    newNode->next = hashTable->table[index];
    hashTable->table[index] = newNode;
}

// Function to search for a key in the hash table
bool search(HashTable* hashTable, char* key) {
    int index = hash(key);
    Node* node = hashTable->table[index];
    while (node!= NULL) {
        if (strcmp(node->key, key) == 0) {
            printf("%s\n", node->value);
            return true;
        }
        node = node->next;
    }
    return false;
}

// Function to delete a key-value pair from the hash table
void delete(HashTable* hashTable, char* key) {
    int index = hash(key);
    Node* node = hashTable->table[index];
    Node* prevNode = NULL;
    while (node!= NULL) {
        if (strcmp(node->key, key) == 0) {
            if (prevNode == NULL) {
                hashTable->table[index] = node->next;
            } else {
                prevNode->next = node->next;
            }
            free(node);
            return;
        }
        prevNode = node;
        node = node->next;
    }
}

// Main function
int main() {
    HashTable hashTable;
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        hashTable.table[i] = NULL;
    }
    insert(&hashTable, "John", "Doe");
    insert(&hashTable, "Jane", "Doe");
    insert(&hashTable, "Bob", "Smith");
    insert(&hashTable, "Alice", "Johnson");
    search(&hashTable, "John");
    search(&hashTable, "Jane");
    search(&hashTable, "Bob");
    search(&hashTable, "Alice");
    delete(&hashTable, "John");
    delete(&hashTable, "Jane");
    delete(&hashTable, "Bob");
    delete(&hashTable, "Alice");
    return 0;
}