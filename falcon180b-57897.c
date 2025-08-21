//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *key;
    int value;
} pair;

pair *createArray(int size) {
    pair *array = malloc(size * sizeof(pair));
    if (array == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    for (int i = 0; i < size; i++) {
        array[i].key = NULL;
        array[i].value = -1;
    }
    return array;
}

int hash(char *key, int size) {
    int sum = 0;
    for (int i = 0; key[i]!= '\0'; i++) {
        sum += key[i];
    }
    return sum % size;
}

void insert(pair *array, char *key, int value, int size) {
    int index = hash(key, size);
    while (array[index].key!= NULL && strcmp(array[index].key, key)!= 0) {
        index = (index + 1) % size;
    }
    array[index].key = strdup(key);
    array[index].value = value;
}

int search(pair *array, char *key, int size) {
    int index = hash(key, size);
    while (array[index].key!= NULL && strcmp(array[index].key, key)!= 0) {
        index = (index + 1) % size;
    }
    if (array[index].key == NULL) {
        return -1;
    }
    return array[index].value;
}

void delete(pair *array, char *key, int size) {
    int index = hash(key, size);
    while (array[index].key!= NULL && strcmp(array[index].key, key)!= 0) {
        index = (index + 1) % size;
    }
    if (array[index].key == NULL) {
        return;
    }
    free(array[index].key);
    array[index].key = NULL;
    array[index].value = -1;
}

void printArray(pair *array, int size) {
    for (int i = 0; i < size; i++) {
        if (array[i].key!= NULL) {
            printf("%s -> %d\n", array[i].key, array[i].value);
        }
    }
}

int main() {
    int size = 10;
    pair *array = createArray(size);

    insert(array, "apple", 1, size);
    insert(array, "banana", 2, size);
    insert(array, "cherry", 3, size);

    printArray(array, size);

    int value = search(array, "apple", size);
    printf("Value of apple: %d\n", value);

    delete(array, "banana", size);

    printArray(array, size);

    return 0;
}