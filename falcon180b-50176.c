//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 1000
#define MAX_NUM_STRINGS 1000000

// Function prototypes
int compare_strings(const void *a, const void *b);
void *allocate_memory(size_t num_bytes);

// Global variables
char **strings;
int num_strings;

int main() {
    FILE *input_file;
    char line[MAX_STRING_LENGTH];
    int i = 0;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Count number of strings in input file
    while (fgets(line, MAX_STRING_LENGTH, input_file)!= NULL) {
        i++;
    }
    fclose(input_file);

    // Allocate memory for strings
    strings = allocate_memory((i + 1) * sizeof(char *));
    if (strings == NULL) {
        printf("Error allocating memory.\n");
        exit(1);
    }

    // Reopen input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error reopening input file.\n");
        exit(1);
    }

    // Read strings from input file
    i = 0;
    while (fgets(line, MAX_STRING_LENGTH, input_file)!= NULL) {
        strings[i] = allocate_memory((strlen(line) + 1) * sizeof(char));
        if (strings[i] == NULL) {
            printf("Error allocating memory.\n");
            exit(1);
        }
        strcpy(strings[i], line);
        i++;
    }
    fclose(input_file);

    // Sort strings in alphabetical order
    qsort(strings, i, sizeof(char *), compare_strings);

    // Print sorted strings
    for (i = 0; i < num_strings; i++) {
        printf("%s\n", strings[i]);
    }

    // Free allocated memory
    for (i = 0; i < num_strings; i++) {
        free(strings[i]);
    }
    free(strings);

    return 0;
}

// Function to compare two strings in alphabetical order
int compare_strings(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

// Function to allocate memory with error checking
void *allocate_memory(size_t num_bytes) {
    void *ptr;

    ptr = malloc(num_bytes);
    if (ptr == NULL) {
        printf("Error allocating memory.\n");
        exit(1);
    }

    return ptr;
}