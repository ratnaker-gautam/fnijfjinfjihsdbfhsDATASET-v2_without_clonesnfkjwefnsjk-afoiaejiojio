//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_ELEMENTS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int value;
} element_t;

element_t *elements = NULL;
int num_elements = 0;

void init() {
    elements = calloc(MAX_ELEMENTS, sizeof(element_t));
    if (elements == NULL) {
        printf("Error: Failed to allocate memory!\n");
        exit(1);
    }
}

void add_element(char *key, int value) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: Hash table is full!\n");
        return;
    }

    int index = hash_function(key);
    if (elements[index].key[0] == '\0') {
        strcpy(elements[index].key, key);
        elements[index].value = value;
        num_elements++;
    } else if (strcmp(elements[index].key, key) == 0) {
        printf("Error: Key already exists!\n");
    }
}

int search_element(char *key) {
    int index = hash_function(key);
    if (elements[index].key[0] == '\0') {
        return -1;
    } else if (strcmp(elements[index].key, key) == 0) {
        return elements[index].value;
    } else {
        return -1;
    }
}

int hash_function(char *key) {
    int sum = 0;
    for (int i = 0; i < strlen(key); i++) {
        sum += key[i];
    }
    return sum % MAX_ELEMENTS;
}

void destroy() {
    free(elements);
}

int main() {
    init();

    add_element("apple", 1);
    add_element("banana", 2);
    add_element("cherry", 3);

    int value = search_element("banana");
    if (value == -1) {
        printf("Key not found!\n");
    } else {
        printf("Value: %d\n", value);
    }

    destroy();

    return 0;
}