//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_SIZE 100
#define MAX_STRING_LENGTH 256

void initializeArray(char strings[ARRAY_SIZE][MAX_STRING_LENGTH], int *count);
void printArray(char strings[ARRAY_SIZE][MAX_STRING_LENGTH], int count);
int linearSearch(char strings[ARRAY_SIZE][MAX_STRING_LENGTH], int count, const char *target);
void displaySearchResult(int index, const char *target);
void getStringInput(char *str);

int main() {
    char strings[ARRAY_SIZE][MAX_STRING_LENGTH];
    int count = 0;
    char target[MAX_STRING_LENGTH];
    int index;

    initializeArray(strings, &count);
    printArray(strings, count);

    printf("Enter a string to search: ");
    getStringInput(target);

    index = linearSearch(strings, count, target);
    displaySearchResult(index, target);

    return 0;
}

void initializeArray(char strings[ARRAY_SIZE][MAX_STRING_LENGTH], int *count) {
    // Initializing array with sample strings
    const char *sampleStrings[] = {
        "alpha", "beta", "gamma", "delta", "epsilon",
        "zeta", "eta", "theta", "iota", "kappa",
        "lambda", "mu", "nu", "xi", "omicron",
        "pi", "rho", "sigma", "tau", "upsilon",
        "phi", "chi", "psi", "omega"
    };

    int sampleSize = sizeof(sampleStrings) / sizeof(sampleStrings[0]);
    *count = sampleSize < ARRAY_SIZE ? sampleSize : ARRAY_SIZE;

    for (int i = 0; i < *count; i++) {
        strncpy(strings[i], sampleStrings[i], MAX_STRING_LENGTH);
    }
}

void printArray(char strings[ARRAY_SIZE][MAX_STRING_LENGTH], int count) {
    printf("Array Elements:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, strings[i]);
    }
}

int linearSearch(char strings[ARRAY_SIZE][MAX_STRING_LENGTH], int count, const char *target) {
    for (int i = 0; i < count; i++) {
        if (strcmp(strings[i], target) == 0) {
            return i; // Found the target, return index
        }
    }
    return -1; // Target not found
}

void displaySearchResult(int index, const char *target) {
    if (index != -1) {
        printf("String '%s' found at index %d.\n", target, index);
    } else {
        printf("String '%s' not found in the array.\n", target);
    }
}

void getStringInput(char *str) {
    fgets(str, MAX_STRING_LENGTH, stdin);
    str[strcspn(str, "\n")] = '\0'; // Remove newline character if present
}