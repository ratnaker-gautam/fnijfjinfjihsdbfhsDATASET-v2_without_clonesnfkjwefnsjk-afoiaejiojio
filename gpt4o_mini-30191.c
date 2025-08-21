//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NAME_COUNT 100

// Function to read names from a user
void readNames(char names[MAX_NAME_COUNT][MAX_NAME_LENGTH], int *count) {
    printf("Enter names (type 'exit' to finish):\n");
    char input[MAX_NAME_LENGTH];
    int index = 0;

    while (1) {
        printf("Name %d: ", index + 1);
        if (fgets(input, sizeof(input), stdin) == NULL) {
            fprintf(stderr, "Error reading input: %s\n", strerror(errno));
            break;
        }
        
        // Remove newline character
        input[strcspn(input, "\n")] = 0; 

        if (strcmp(input, "exit") == 0) {
            break; // Exit on command
        }

        // Error handling for name length
        if (strlen(input) >= MAX_NAME_LENGTH) {
            fprintf(stderr, "Error: Name is too long. Maximum length is %d characters.\n", MAX_NAME_LENGTH - 1);
            continue;
        }

        // Storing the name in the array
        strncpy(names[index], input, MAX_NAME_LENGTH);
        index++;
        
        // Error handling for exceeding the maximum count
        if (index >= MAX_NAME_COUNT) {
            fprintf(stderr, "Error: Maximum name count reached. You can only enter %d names.\n", MAX_NAME_COUNT);
            break;
        }
    }

    *count = index; // Update the count of names entered
}

// Function to display the names
void displayNames(char names[MAX_NAME_COUNT][MAX_NAME_LENGTH], int count) {
    if (count == 0) {
        printf("No names to display.\n");
        return;
    }
    
    printf("You've entered the following names:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, names[i]);
    }
}

// Custom function to handle memory allocation for a dynamic array of names
char **allocateNamesArray(int count) {
    char **names = malloc(count * sizeof(char *));
    if (names == NULL) {
        fprintf(stderr, "Error allocating memory: %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < count; i++) {
        names[i] = malloc(MAX_NAME_LENGTH * sizeof(char));
        if (names[i] == NULL) {
            fprintf(stderr, "Error allocating memory for name %d: %s\n", i + 1, strerror(errno));
            exit(EXIT_FAILURE);
        }
    }
    return names;
}

// Main function to orchestrate reading and displaying names
int main() {
    char names[MAX_NAME_COUNT][MAX_NAME_LENGTH];
    int nameCount = 0;

    readNames(names, &nameCount);
    displayNames(names, nameCount);

    // Instead of freeing memory, we exit the program gracefully
    // However, in a more complex example, always ensure to free any allocated memory.
    printf("Thanks for using the name collector. Have a great day!\n");
    return 0;
}