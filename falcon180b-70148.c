//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *key;
    int value;
} Pair;

Pair arr[MAX_SIZE];
int size = 0;

void insert(char *key, int value) {
    if (size == MAX_SIZE) {
        printf("Error: Array is full\n");
        return;
    }
    Pair new_pair = {.key = key,.value = value};
    arr[size++] = new_pair;
}

int search(char *key) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(arr[i].key, key) == 0) {
            return arr[i].value;
        }
    }
    return -1;
}

void delete(char *key) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(arr[i].key, key) == 0) {
            memmove(&arr[i], &arr[i + 1], (size - i - 1) * sizeof(Pair));
            size--;
            return;
        }
    }
}

void print() {
    int i;
    for (i = 0; i < size; i++) {
        printf("%s %d\n", arr[i].key, arr[i].value);
    }
}

int main() {
    insert("apple", 10);
    insert("banana", 20);
    insert("orange", 30);
    insert("grape", 40);
    print();

    int value = search("banana");
    if (value!= -1) {
        printf("Value of banana is %d\n", value);
    } else {
        printf("Banana not found\n");
    }

    delete("banana");
    print();

    return 0;
}