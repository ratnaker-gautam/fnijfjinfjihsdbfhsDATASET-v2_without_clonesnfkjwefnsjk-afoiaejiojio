//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000 // maximum size of the array
#define MAX_ELEMENTS 100 // maximum number of elements in the array
#define MAX_KEY_SIZE 100 // maximum size of the key

typedef struct {
    char key[MAX_KEY_SIZE]; // key
    int value; // value
} element;

element array[MAX_SIZE]; // array to hold elements
int num_elements = 0; // number of elements in the array

void initialize_array() {
    num_elements = 0;
}

void insert_element(char *key, int value) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: array is full\n");
        return;
    }
    strcpy(array[num_elements].key, key);
    array[num_elements].value = value;
    num_elements++;
}

int search_element(char *key) {
    int i;
    for (i = 0; i < num_elements; i++) {
        if (strcmp(array[i].key, key) == 0) {
            return array[i].value;
        }
    }
    return -1; // element not found
}

int main() {
    initialize_array();
    insert_element("apple", 1);
    insert_element("banana", 2);
    insert_element("orange", 3);
    insert_element("grape", 4);
    insert_element("pear", 5);
    insert_element("kiwi", 6);
    insert_element("peach", 7);
    insert_element("watermelon", 8);
    insert_element("strawberry", 9);
    insert_element("blueberry", 10);

    int value = search_element("orange");
    if (value!= -1) {
        printf("Value for orange: %d\n", value);
    } else {
        printf("Element not found\n");
    }

    return 0;
}