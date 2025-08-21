//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

// Structure to store data
typedef struct {
    int key;
    int value;
} Data;

// Function to initialize the hash table
void init(Data* hashTable) {
    for (int i = 0; i < MAX_SIZE; i++) {
        hashTable[i].key = -1;
        hashTable[i].value = 0;
    }
}

// Function to hash the key
int hash(int key, int size) {
    return key % size;
}

// Function to insert data into the hash table
void insert(Data* hashTable, int key, int value) {
    int index = hash(key, MAX_SIZE);
    while (hashTable[index].key!= -1 && hashTable[index].key!= key) {
        index = (index + 1) % MAX_SIZE;
    }
    hashTable[index].key = key;
    hashTable[index].value = value;
}

// Function to search for data in the hash table
int search(Data* hashTable, int key) {
    int index = hash(key, MAX_SIZE);
    while (hashTable[index].key!= -1 && hashTable[index].key!= key) {
        index = (index + 1) % MAX_SIZE;
    }
    if (hashTable[index].key == key) {
        return hashTable[index].value;
    } else {
        return -1;
    }
}

// Main function to test the hash table
int main() {
    Data hashTable[MAX_SIZE];
    init(hashTable);

    int choice;
    do {
        printf("1. Insert\n2. Search\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                int key, value;
                printf("Enter key: ");
                scanf("%d", &key);
                printf("Enter value: ");
                scanf("%d", &value);
                insert(hashTable, key, value);
                break;
            }
            case 2: {
                int key;
                printf("Enter key: ");
                scanf("%d", &key);
                int result = search(hashTable, key);
                if (result == -1) {
                    printf("Key not found\n");
                } else {
                    printf("Value: %d\n", result);
                }
                break;
            }
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (1);

    return 0;
}