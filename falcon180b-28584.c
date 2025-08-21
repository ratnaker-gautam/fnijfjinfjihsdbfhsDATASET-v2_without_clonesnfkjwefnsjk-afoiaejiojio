//Falcon-180B DATASET v1.0 Category: Memory management ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of strings that can be stored
#define MAX_STRINGS 100

// Define the structure to hold the strings
typedef struct {
    char *string;
    int length;
} String;

// The array of strings
String strings[MAX_STRINGS];

// The number of strings currently in the array
int num_strings = 0;

// Function to initialize the memory for the program
void init() {
    for (int i = 0; i < MAX_STRINGS; i++) {
        strings[i].string = NULL;
        strings[i].length = 0;
    }
}

// Function to add a string to the array
void add_string(char *str) {
    if (num_strings >= MAX_STRINGS) {
        printf("Error: Maximum number of strings reached.\n");
        return;
    }

    strings[num_strings].string = malloc(strlen(str) + 1);
    if (strings[num_strings].string == NULL) {
        printf("Error: Out of memory.\n");
        return;
    }

    strcpy(strings[num_strings].string, str);
    strings[num_strings].length = strlen(str);

    num_strings++;
}

// Function to print all the strings in the array
void print_strings() {
    for (int i = 0; i < num_strings; i++) {
        printf("%d: %s\n", i, strings[i].string);
    }
}

// Function to free the memory used by the program
void cleanup() {
    for (int i = 0; i < num_strings; i++) {
        free(strings[i].string);
    }
}

int main() {
    init();

    add_string("Hello, world!");
    add_string("How are you today?");

    print_strings();

    cleanup();

    return 0;
}