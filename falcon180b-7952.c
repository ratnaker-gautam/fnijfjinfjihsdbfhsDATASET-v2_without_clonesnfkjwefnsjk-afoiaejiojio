//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000000

typedef struct {
    char *key;
    int value;
} entry_t;

entry_t *entries = NULL;
int num_entries = 0;

void init() {
    entries = malloc(MAX_SIZE * sizeof(entry_t));
    if (entries == NULL) {
        printf("Error: Could not allocate memory for entries.\n");
        exit(1);
    }
    num_entries = 0;
}

int hash(char *key) {
    int sum = 0;
    int i;
    for (i = 0; i < strlen(key); i++) {
        sum += key[i];
    }
    return sum % MAX_SIZE;
}

void insert(char *key, int value) {
    int index = hash(key);
    int i;
    for (i = 0; i < num_entries; i++) {
        if (entries[index].key == NULL) {
            entries[index].key = strdup(key);
            entries[index].value = value;
            num_entries++;
            return;
        }
        if (strcmp(entries[index].key, key) == 0) {
            entries[index].value = value;
            return;
        }
        index = (index + 1) % MAX_SIZE;
    }
}

int search(char *key) {
    int index = hash(key);
    int i;
    for (i = 0; i < num_entries; i++) {
        if (entries[index].key == NULL) {
            return -1;
        }
        if (strcmp(entries[index].key, key) == 0) {
            return entries[index].value;
        }
        index = (index + 1) % MAX_SIZE;
    }
    return -1;
}

void destroy() {
    int i;
    for (i = 0; i < num_entries; i++) {
        free(entries[i].key);
    }
    free(entries);
}

int main() {
    init();
    insert("apple", 1);
    insert("banana", 2);
    insert("cherry", 3);
    int value = search("banana");
    printf("Value for banana: %d\n", value);
    destroy();
    return 0;
}