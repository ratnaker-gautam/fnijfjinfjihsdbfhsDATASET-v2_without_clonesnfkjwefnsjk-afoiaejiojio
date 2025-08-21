//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char key[50];
    struct node* next;
} Node;

typedef struct hashtable {
    int size;
    int count;
    Node* array[1000];
} HashTable;

HashTable createHashTable(int size) {
    HashTable hashTable = {size, 0};
    for (int i = 0; i < size; i++) {
        hashTable.array[i] = NULL;
    }
    return hashTable;
}

int hashFunction(char* key, int size) {
    int hash = 0;
    for (int i = 0; key[i]; i++) {
        hash = (hash << 2) ^ key[i];
    }
    return hash % size;
}

void insert(HashTable* hashTable, char* key) {
    int hash = hashFunction(key, hashTable->size);
    Node* newNode = malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation error\n");
        return;
    }
    strcpy(newNode->key, key);
    newNode->next = hashTable->array[hash];
    hashTable->array[hash] = newNode;
    hashTable->count++;
}

void deleteNode(HashTable* hashTable, Node* node) {
    if (node == NULL) {
        return;
    }
    if (node->next == NULL) {
        free(node);
        hashTable->count--;
        return;
    }
    Node* temp = node->next;
    deleteNode(hashTable, temp);
    free(node);
    hashTable->count--;
}

void delete(HashTable* hashTable, char* key) {
    int hash = hashFunction(key, hashTable->size);
    Node* current = hashTable->array[hash];
    Node* prev = NULL;
    while (current!= NULL) {
        if (strcmp(current->key, key) == 0) {
            deleteNode(hashTable, current);
            break;
        }
        prev = current;
        current = current->next;
    }
}

void printHashTable(HashTable* hashTable) {
    printf("HashTable size: %d\n", hashTable->size);
    printf("HashTable count: %d\n", hashTable->count);
    for (int i = 0; i < hashTable->size; i++) {
        Node* current = hashTable->array[i];
        while (current!= NULL) {
            printf("%s ", current->key);
            current = current->next;
        }
        printf("\n");
    }
}

int main() {
    HashTable hashTable = createHashTable(1000);
    insert(&hashTable, "hello");
    insert(&hashTable, "world");
    insert(&hashTable, "database");
    printHashTable(&hashTable);
    delete(&hashTable, "hello");
    printHashTable(&hashTable);
    return 0;
}