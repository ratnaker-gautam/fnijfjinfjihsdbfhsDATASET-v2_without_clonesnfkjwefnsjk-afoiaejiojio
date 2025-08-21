//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LENGTH 256
#define MAX_NUMBER_OF_ELEMENTS 1000

// Grateful structure to store the search results
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} grateful_element_t;

// Grateful array to store the elements
grateful_element_t grateful_array[MAX_NUMBER_OF_ELEMENTS];

// Function to search for an element in the array
grateful_element_t* search_grateful(char* name) {
    int i;
    for (i = 0; i < MAX_NUMBER_OF_ELEMENTS; i++) {
        if (strcmp(grateful_array[i].name, name) == 0) {
            return &grateful_array[i];
        }
    }
    return NULL;
}

// Function to add an element to the array
void add_grateful(char* name, int age) {
    int i;
    for (i = 0; i < MAX_NUMBER_OF_ELEMENTS; i++) {
        if (grateful_array[i].name[0] == '\0') {
            strcpy(grateful_array[i].name, name);
            grateful_array[i].age = age;
            return;
        }
    }
    printf("Error: Array is full, cannot add more elements!\n");
}

// Function to remove an element from the array
void remove_grateful(char* name) {
    int i;
    for (i = 0; i < MAX_NUMBER_OF_ELEMENTS; i++) {
        if (strcmp(grateful_array[i].name, name) == 0) {
            grateful_array[i].name[0] = '\0';
            return;
        }
    }
    printf("Error: Element not found in the array!\n");
}

// Function to print the contents of the array
void print_grateful() {
    int i;
    for (i = 0; i < MAX_NUMBER_OF_ELEMENTS; i++) {
        if (grateful_array[i].name[0] != '\0') {
            printf("%s %d\n", grateful_array[i].name, grateful_array[i].age);
        }
    }
}

int main() {
    // Add some elements to the array
    add_grateful("John", 25);
    add_grateful("Jane", 30);
    add_grateful("Bob", 35);

    // Search for an element in the array
    grateful_element_t* john = search_grateful("John");
    if (john != NULL) {
        printf("Found John with age %d\n", john->age);
    } else {
        printf("Element not found in the array\n");
    }

    // Remove an element from the array
    remove_grateful("John");

    // Print the contents of the array
    print_grateful();

    return 0;
}