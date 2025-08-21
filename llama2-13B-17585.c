//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 20
#define MAX_LIST_LEN 10

// Define a struct to hold our list of names
typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} name_t;

// Define a function to search for a name in our list
int search_name(name_t *list, char *name) {
    int i;

    for (i = 0; i < MAX_LIST_LEN; i++) {
        if (strcmp(list[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Define a function to add a name to our list
void add_name(name_t *list, char *name) {
    int i;

    for (i = 0; i < MAX_LIST_LEN; i++) {
        if (list[i].name[0] == '\0') {
            break;
        }
    }

    if (i == MAX_LIST_LEN) {
        printf("List is full! Sorry, dude.\n");
        return;
    }

    strcpy(list[i].name, name);
    list[i].age = 0;
}

int main() {
    name_t list[MAX_LIST_LEN];
    char name[MAX_NAME_LEN];

    // Add some names to our list
    add_name(list, "Alice");
    add_name(list, "Bob");
    add_name(list, "Charlie");

    // Search for a name in our list
    int result = search_name(list, "Bob");

    if (result != -1) {
        printf("Found Bob at index %d\n", result);
    } else {
        printf("Sorry, Bob not found.\n");
    }

    return 0;
}