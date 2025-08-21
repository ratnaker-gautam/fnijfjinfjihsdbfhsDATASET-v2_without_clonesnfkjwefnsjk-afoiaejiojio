//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *key;
    int value;
} Entry;

void initialize(Entry *table, int size) {
    for (int i = 0; i < size; i++) {
        table[i].key = NULL;
        table[i].value = -1;
    }
}

int hash(char *key, int size) {
    int sum = 0;
    for (int i = 0; i < strlen(key); i++) {
        sum += key[i];
    }
    return sum % size;
}

int search(Entry *table, char *key, int size) {
    int index = hash(key, size);
    int step = 1;
    while (table[index].key!= NULL && strcmp(table[index].key, key)!= 0) {
        index = (index + step * hash(key, size)) % size;
        step++;
    }
    if (table[index].key == NULL) {
        return -1;
    } else {
        return table[index].value;
    }
}

void insert(Entry *table, char *key, int value, int size) {
    int index = hash(key, size);
    int step = 1;
    while (table[index].key!= NULL && strcmp(table[index].key, key)!= 0) {
        index = (index + step * hash(key, size)) % size;
        step++;
    }
    if (table[index].key == NULL) {
        table[index].key = strdup(key);
        table[index].value = value;
    } else {
        printf("Key already exists!\n");
    }
}

int main() {
    Entry table[MAX_SIZE];
    int size = 10;
    initialize(table, size);

    insert(table, "apple", 1, size);
    insert(table, "banana", 2, size);
    insert(table, "cherry", 3, size);

    int value1 = search(table, "apple", size);
    int value2 = search(table, "banana", size);
    int value3 = search(table, "cherry", size);
    int value4 = search(table, "orange", size);

    printf("Value of apple: %d\n", value1);
    printf("Value of banana: %d\n", value2);
    printf("Value of cherry: %d\n", value3);
    printf("Value of orange: %d\n", value4);

    return 0;
}