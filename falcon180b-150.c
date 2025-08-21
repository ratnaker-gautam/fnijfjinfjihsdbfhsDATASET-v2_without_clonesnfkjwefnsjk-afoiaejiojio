//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 50
#define MAX_VALUE_LEN 200
#define HASH_TABLE_SIZE 1000

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} HashTableEntry;

HashTableEntry hashTable[HASH_TABLE_SIZE];

int hash(char* key) {
    int hashVal = 0;
    int i = 0;
    while (key[i]) {
        hashVal += key[i];
        i++;
    }
    return hashVal % HASH_TABLE_SIZE;
}

void insert(char* key, char* value) {
    int index = hash(key);
    int i = 0;
    while (hashTable[index].key[i]) {
        if (strcmp(hashTable[index].key, key) == 0) {
            strcpy(hashTable[index].value, value);
            return;
        }
        i++;
    }
    strcpy(hashTable[index].key, key);
    strcpy(hashTable[index].value, value);
}

void search(char* key) {
    int index = hash(key);
    int i = 0;
    while (hashTable[index].key[i]) {
        if (strcmp(hashTable[index].key, key) == 0) {
            printf("Value: %s\n", hashTable[index].value);
            return;
        }
        i++;
    }
    printf("Key not found.\n");
}

void delete(char* key) {
    int index = hash(key);
    int i = 0;
    while (hashTable[index].key[i]) {
        if (strcmp(hashTable[index].key, key) == 0) {
            memset(hashTable[index].key, 0, MAX_KEY_LEN);
            memset(hashTable[index].value, 0, MAX_VALUE_LEN);
            return;
        }
        i++;
    }
}

int main() {
    int choice;

    do {
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Delete\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char key[MAX_KEY_LEN], value[MAX_VALUE_LEN];
                printf("Enter key: ");
                scanf("%s", key);
                printf("Enter value: ");
                scanf("%s", value);
                insert(key, value);
                break;
            case 2:
                printf("Enter key to search: ");
                scanf("%s", key);
                search(key);
                break;
            case 3:
                printf("Enter key to delete: ");
                scanf("%s", key);
                delete(key);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}