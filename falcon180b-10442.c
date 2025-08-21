//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 50
#define MAX_VALUE_SIZE 100
#define HASH_TABLE_SIZE 100

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} HashTableEntry;

HashTableEntry hashTable[HASH_TABLE_SIZE];

int hash(char* key) {
    int hashValue = 0;
    int i = 0;
    while (key[i]!= '\0') {
        hashValue += key[i];
        i++;
    }
    return hashValue % HASH_TABLE_SIZE;
}

void insert(char* key, char* value) {
    int index = hash(key);
    HashTableEntry* entry = &hashTable[index];
    if (entry->key[0] == '\0') {
        strcpy(entry->key, key);
        strcpy(entry->value, value);
    } else {
        printf("Error: Key already exists in hash table.\n");
    }
}

void search(char* key) {
    int index = hash(key);
    HashTableEntry* entry = &hashTable[index];
    if (entry->key[0]!= '\0') {
        if (strcmp(entry->key, key) == 0) {
            printf("%s -> %s\n", entry->key, entry->value);
        } else {
            printf("Error: Key not found in hash table.\n");
        }
    } else {
        printf("Error: Key not found in hash table.\n");
    }
}

void delete(char* key) {
    int index = hash(key);
    HashTableEntry* entry = &hashTable[index];
    if (entry->key[0]!= '\0') {
        if (strcmp(entry->key, key) == 0) {
            entry->key[0] = '\0';
            entry->value[0] = '\0';
        } else {
            printf("Error: Key not found in hash table.\n");
        }
    } else {
        printf("Error: Key not found in hash table.\n");
    }
}

int main() {
    insert("apple", "red");
    insert("banana", "yellow");
    insert("orange", "orange");

    search("apple");
    search("banana");
    search("orange");

    delete("apple");
    delete("banana");
    delete("orange");

    return 0;
}