//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to swap characters in a string
void swap(char *str, int i, int j) {
    char temp;
    temp = str[i];
    str[i] = str[j];
    str[j] = temp;
}

// Recursive function to generate permutations
void generatePermutations(char *str, int left, int right) {
    if (left == right) {
        printf("%s\n", str);
    } else {
        for (int i = left; i <= right; i++) {
            swap(str, left, i); // Swap current index with the left
            generatePermutations(str, left + 1, right); // Recurse
            swap(str, left, i); // Backtrack (swap back)
        }
    }
}

// Function to read a string safely
char* readString(int maxSize) {
    char *input = malloc(maxSize);
    if (!input) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    
    if (fgets(input, maxSize, stdin) != NULL) {
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0'; // Remove the newline character
        }
    } else {
        fprintf(stderr, "Input error.\n");
        free(input);
        exit(EXIT_FAILURE);
    }
    
    return input;
}

int main() {
    const int MAX_SIZE = 100;
    printf("Welcome to the Permutation Generator!\n");
    printf("Please enter a string (max %d characters): ", MAX_SIZE - 1);
    
    // Read user input
    char *inputString = readString(MAX_SIZE);
    
    // Get the length of the string
    int length = strlen(inputString);
    
    printf("Generating permutations for: %s\n", inputString);
    generatePermutations(inputString, 0, length - 1);
    
    // Clean up allocated memory
    free(inputString);
    
    printf("All permutations generated successfully. Goodbye!\n");
    return 0;
}