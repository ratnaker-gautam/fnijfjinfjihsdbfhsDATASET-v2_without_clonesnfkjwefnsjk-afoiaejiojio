//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10000

typedef struct {
    char *key;
    int value;
} Pair;

Pair *create(char *key, int value) {
    Pair *p = (Pair*)malloc(sizeof(Pair));
    if (p == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    p->key = (char*)malloc(strlen(key)+1);
    if (p->key == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    strcpy(p->key, key);
    p->value = value;
    return p;
}

void insert(Pair *table[], int size, char *key, int value) {
    int i = hash(key, size);
    while (table[i]!= NULL) {
        if (strcmp(table[i]->key, key) == 0) {
            table[i]->value = value;
            return;
        }
        i = (i+1) % size;
    }
    table[i] = create(key, value);
}

int search(Pair *table[], int size, char *key) {
    int i = hash(key, size);
    while (table[i]!= NULL) {
        if (strcmp(table[i]->key, key) == 0) {
            return table[i]->value;
        }
        i = (i+1) % size;
    }
    return -1;
}

int hash(char *key, int size) {
    int sum = 0;
    while (*key) {
        sum += *key;
        key++;
    }
    return sum % size;
}

int main() {
    Pair *table[MAX_SIZE];
    int i, n;

    for (i=0; i<MAX_SIZE; i++) {
        table[i] = NULL;
    }

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    char key[100];
    int value;

    for (i=0; i<n; i++) {
        printf("Enter the key: ");
        scanf("%s", key);
        printf("Enter the value: ");
        scanf("%d", &value);
        insert(table, MAX_SIZE, key, value);
    }

    char search_key[100];

    while (1) {
        printf("Enter the key to search: ");
        scanf("%s", search_key);
        int result = search(table, MAX_SIZE, search_key);
        if (result == -1) {
            printf("Key not found\n");
        } else {
            printf("Value: %d\n", result);
        }
    }

    return 0;
}