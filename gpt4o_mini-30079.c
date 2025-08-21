//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compare two strings (for alphabetical order)
int compareStrings(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

// Function to display the current list of names
void displayNames(char **names, int count) {
    printf("\nList of Names:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, names[i]);
    }
}

// Main sorting program
int main() {
    // MAX_NAMES defines the max number of names
    #define MAX_NAMES 100
    char *names[MAX_NAMES];
    int count = 0;
    char buffer[100];

    printf("Welcome to the Magical Name Sorter!\n");
    printf("Please enter a maximum of %d names. Type 'exit' to finish entering.\n", MAX_NAMES);

    // Input loop
    while (count < MAX_NAMES) {
        printf("Enter name %d: ", count + 1);
        fgets(buffer, sizeof(buffer), stdin);
        
        // Remove trailing newline
        buffer[strcspn(buffer, "\n")] = 0;

        // Break out of the loop if user types 'exit'
        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        // Allocate memory for the name and store it
        names[count] = malloc(strlen(buffer) + 1);
        if (names[count] != NULL) {
            strcpy(names[count], buffer);
            count++;
        } else {
            printf("Memory allocation failed. Please try again.\n");
        }
    }

    // Display names before sorting
    displayNames(names, count);

    // Sort the names using qsort
    qsort(names, count, sizeof(char *), compareStrings);

    // Display names after sorting
    printf("\nNames after sorting (alphabetical):\n");
    displayNames(names, count);

    // Free the allocated memory
    for (int i = 0; i < count; i++) {
        free(names[i]);
    }

    printf("\nThank you for using the Magical Name Sorter! Goodbye!\n");
    return 0;
}