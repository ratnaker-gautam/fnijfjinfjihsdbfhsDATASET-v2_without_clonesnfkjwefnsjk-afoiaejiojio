//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 100000
#define TABLE_SIZE 1024

typedef struct {
    int key;
    char name[32];
} Data;

void initTable(int tableSize) {
    int i;
    Data hashTable[tableSize];

    for (i = 0; i < tableSize; i++) {
        hashTable[i].key = -1;
    }
}

int hashFunction(int key, int tableSize) {
    return key % tableSize;
}

void insert(Data element, int tableSize, Data hashTable[]) {
    int index = hashFunction(element.key, tableSize);
    if (hashTable[index].key == -1) {
        hashTable[index] = element;
    } else {
        int i = index;
        while (hashTable[i].key != -1 && hashTable[i].key != element.key) {
            i++;
            if (i >= tableSize) {
                printf("Table overflow! Element %d could not be inserted.\n", element.key);
                return;
            }
        }
        hashTable[i] = element;
    }
}

int search(int key, int tableSize, Data hashTable[]) {
    int index = hashFunction(key, tableSize);

    if (hashTable[index].key == key) {
        return index;
    }

    int i = index;
    while (i < tableSize && hashTable[i].key != key) {
        i++;
    }

    if (i >= tableSize) {
        printf("Element %d not found!\n", key);
        return -1;
    }

    return i;
}

int main() {
    srand(time(NULL));
    Data dataSet[MAX_ELEMENTS];
    int i, j, k;
    int tableSize = TABLE_SIZE;
    Data hashTable[tableSize];

    initTable(tableSize);

    printf("Creating %d random elements...\n", MAX_ELEMENTS);

    for (i = 0; i < MAX_ELEMENTS; i++) {
        dataSet[i].key = rand() % 100000;
        strcpy(dataSet[i].name, "Element");
        insert(dataSet[i], tableSize, hashTable);
    }

    printf("Performing random searches...\n");

    for (j = 0; j < 10; j++) {
        k = rand() % MAX_ELEMENTS;
        int index = search(dataSet[k].key, tableSize, hashTable);

        if (index != -1) {
            printf("Element %d found at index %d.\n", dataSet[k].key, index);
        }
    }

    return 0;
}