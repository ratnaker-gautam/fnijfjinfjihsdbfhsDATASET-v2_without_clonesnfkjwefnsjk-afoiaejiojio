//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// define the maximum number of elements in the database
#define MAX_ELEMENTS 100

// define the maximum length of each element
#define MAX_LENGTH 50

// define the structure of each element in the database
typedef struct {
    char data[MAX_LENGTH];
    int index;
} element_t;

// define the database
element_t database[MAX_ELEMENTS];

// define the number of elements in the database
int num_elements = 0;

void add_element(char *data) {
    // check if the database is full
    if (num_elements == MAX_ELEMENTS) {
        printf("Error: database is full.\n");
        return;
    }

    // find the next available index
    int index = 0;
    while (index < num_elements && strcmp(database[index].data, data) == 0) {
        index++;
    }

    // add the new element
    strcpy(database[index].data, data);
    database[index].index = index;
    num_elements++;
}

void remove_element(char *data) {
    // find the index of the element to remove
    int index = 0;
    while (index < num_elements && strcmp(database[index].data, data)!= 0) {
        index++;
    }

    // check if the element was found
    if (index == num_elements) {
        printf("Error: element not found.\n");
        return;
    }

    // remove the element
    for (int i = index; i < num_elements - 1; i++) {
        strcpy(database[i].data, database[i+1].data);
        database[i].index = i;
    }
    num_elements--;
}

void search_element(char *data) {
    // find the index of the element
    int index = 0;
    while (index < num_elements && strcmp(database[index].data, data)!= 0) {
        index++;
    }

    // check if the element was found
    if (index == num_elements) {
        printf("Element not found.\n");
        return;
    }

    // print the index of the element
    printf("Element found at index %d.\n", database[index].index);
}

int main() {
    // test the database functions
    add_element("apple");
    add_element("banana");
    add_element("cherry");
    search_element("banana");
    remove_element("banana");
    search_element("banana");

    return 0;
}