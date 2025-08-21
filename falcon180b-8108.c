//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define HASH_TABLE_SIZE 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} HashTableEntry;

HashTableEntry hashTable[HASH_TABLE_SIZE];

unsigned int hash(char* key) {
    unsigned int hashValue = 0;
    for (int i = 0; i < strlen(key); i++) {
        hashValue += key[i];
    }
    return hashValue % HASH_TABLE_SIZE;
}

void insert(char* key, char* value) {
    unsigned int index = hash(key);
    HashTableEntry* entry = &hashTable[index];
    while (entry->key[0]!= '\0') {
        if (strcmp(entry->key, key) == 0) {
            strcpy(entry->value, value);
            return;
        }
        entry++;
    }
    strcpy(entry->key, key);
    strcpy(entry->value, value);
}

char* search(char* key) {
    unsigned int index = hash(key);
    HashTableEntry* entry = &hashTable[index];
    while (entry->key[0]!= '\0') {
        if (strcmp(entry->key, key) == 0) {
            return entry->value;
        }
        entry++;
    }
    return NULL;
}

int main() {
    insert("apple", "red");
    insert("banana", "yellow");
    insert("cherry", "red");

    char* appleColor = search("apple");
    printf("Apple color: %s\n", appleColor);

    return 0;
}