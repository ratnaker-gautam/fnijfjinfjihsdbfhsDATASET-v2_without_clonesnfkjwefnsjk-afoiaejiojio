//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *str;
    int len;
} string_t;

typedef struct {
    string_t *strs;
    int size;
} string_array_t;

void init_string_array(string_array_t *array) {
    array->strs = (string_t *) malloc(MAX_SIZE * sizeof(string_t));
    array->size = 0;
}

void add_string(string_array_t *array, char *str) {
    if (array->size >= MAX_SIZE) {
        printf("Error: string array is full.\n");
        return;
    }
    array->strs[array->size] = (string_t) {.str = str,.len = strlen(str) };
    array->size++;
}

int search_string(string_array_t *array, char *needle) {
    int i;
    for (i = 0; i < array->size; i++) {
        if (strstr(array->strs[i].str, needle)!= NULL) {
            return i;
        }
    }
    return -1;
}

int main() {
    string_array_t strings;
    init_string_array(&strings);

    add_string(&strings, "Hello, world!");
    add_string(&strings, "Lorem ipsum dolor sit amet.");
    add_string(&strings, "Consectetur adipiscing elit.");
    add_string(&strings, "Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua.");
    add_string(&strings, "Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat.");
    add_string(&strings, "Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur.");
    add_string(&strings, "Excepteur sint occaee cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.");

    int index = search_string(&strings, "Lorem ipsum");
    if (index == -1) {
        printf("The string 'Lorem ipsum' was not found.\n");
    } else {
        printf("The string 'Lorem ipsum' was found at index %d.\n", index);
    }

    return 0;
}