//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 256
#define MAX_ARRAY_SIZE 100

// Structure to store name and position in array
typedef struct {
    char name[MAX_NAME_LENGTH];
    int position;
} name_position_t;

// Function to search for a name in the array
int search_name(name_position_t *array, int size, char *name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(array[i].name, name) == 0) {
            return array[i].position;
        }
    }
    return -1;
}

// Function to add a name to the array
void add_name(name_position_t *array, int size, char *name) {
    int i;
    for (i = 0; i < size; i++) {
        if (array[i].name[0] == '\0') {
            break;
        }
    }
    if (i == size) {
        printf("Array is full, cannot add more names\n");
        return;
    }
    strcpy(array[i].name, name);
    array[i].position = i;
}

// Function to remove a name from the array
void remove_name(name_position_t *array, int size, char *name) {
    int i, j;
    for (i = 0; i < size; i++) {
        if (strcmp(array[i].name, name) == 0) {
            break;
        }
    }
    if (i == size) {
        printf("Name not found in the array\n");
        return;
    }
    j = i;
    for (; j < size - 1; j++) {
        array[j] = array[j + 1];
    }
    array[j].name[0] = '\0';
    array[j].position = j;
    size--;
}

int main() {
    int i, j, size;
    name_position_t array[MAX_ARRAY_SIZE];
    char name[MAX_NAME_LENGTH];

    // Initialize the array with some names
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        array[i].name[0] = '\0';
        array[i].position = i;
    }
    strcpy(array[0].name, "Alice");
    array[1].name[0] = '\0';
    array[2].name[0] = '\0';
    array[3].name[0] = '\0';

    // Search for a name in the array
    printf("Enter a name to search: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    int position = search_name(array, MAX_ARRAY_SIZE, name);
    if (position != -1) {
        printf("Found %s at position %d\n", name, position);
    } else {
        printf("Name not found in the array\n");
    }

    // Add a new name to the array
    printf("Enter a new name to add: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    add_name(array, MAX_ARRAY_SIZE, name);

    // Remove a name from the array
    printf("Enter a name to remove: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    remove_name(array, MAX_ARRAY_SIZE, name);

    return 0;
}