//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to trim whitespace and convert to lowercase
char *normalize_input(const char *input) {
    char *normalized = (char *)malloc(MAX_LENGTH);
    if (!normalized) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_LENGTH - 1; i++) {
        if (!isspace(input[i])) {
            normalized[j++] = tolower(input[i]);
        }
    }
    normalized[j] = '\0'; // null-terminate the string
    return normalized;
}

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

int main() {
    char input[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Enter a string (max %d characters): ", MAX_LENGTH - 1);
    fgets(input, sizeof(input), stdin);

    // Remove newline character if exists
    input[strcspn(input, "\n")] = 0;

    char *normalized = normalize_input(input);
    printf("Normalized input for checking: '%s'\n", normalized);

    if (is_palindrome(normalized)) {
        printf("The string '%s' is a palindrome.\n", input);
    } else {
        printf("The string '%s' is not a palindrome.\n", input);
    }

    free(normalized); // Free allocated memory

    return 0;
}