//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char *key;
    int value;
} Entry;

void createTable(Entry table[], int size) {
    for (int i = 0; i < size; i++) {
        table[i].key = (char *)malloc(MAX_SIZE * sizeof(char));
        table[i].value = -1;
    }
}

void destroyTable(Entry table[], int size) {
    for (int i = 0; i < size; i++) {
        free(table[i].key);
    }
    free(table);
}

int hash(char *str, int size) {
    int sum = 0;
    for (int i = 0; str[i]!= '\0'; i++) {
        sum += str[i];
    }
    return sum % size;
}

void insert(Entry table[], int size, char *key, int value) {
    int index = hash(key, size);
    while (table[index].value!= -1) {
        if (strcmp(table[index].key, key) == 0) {
            table[index].value = value;
            return;
        }
        index = (index + 1) % size;
    }
    table[index].key = strdup(key);
    table[index].value = value;
}

int search(Entry table[], int size, char *key) {
    int index = hash(key, size);
    while (table[index].value!= -1) {
        if (strcmp(table[index].key, key) == 0) {
            return table[index].value;
        }
        index = (index + 1) % size;
    }
    return -1;
}

int main() {
    Entry table[MAX_SIZE];
    createTable(table, MAX_SIZE);

    insert(table, MAX_SIZE, "apple", 1);
    insert(table, MAX_SIZE, "banana", 2);
    insert(table, MAX_SIZE, "cherry", 3);

    int value = search(table, MAX_SIZE, "banana");
    if (value!= -1) {
        printf("Value for banana: %d\n", value);
    } else {
        printf("Value not found.\n");
    }

    destroyTable(table, MAX_SIZE);
    return 0;
}