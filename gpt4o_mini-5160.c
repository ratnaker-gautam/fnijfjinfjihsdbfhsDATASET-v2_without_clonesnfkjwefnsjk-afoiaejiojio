//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to clear the new line character from input
void clearNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

// Function to check if a character is alphanumeric
int is_alphanumeric(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

// Function to convert a character to lowercase
char to_lowercase(char c) {
    return (c >= 'A' && c <= 'Z') ? c + 32 : c;
}

// Function to preprocess the string
void preprocess_string(const char *input, char *processed) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (is_alphanumeric(input[i])) {
            processed[j++] = to_lowercase(input[i]);
        }
    }
    processed[j] = '\0';  // Null-terminate the processed string
}

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        if (str[left] != str[right]) {
            return 0;  // Not a palindrome
        }
        left++;
        right--;
    }
    return 1;  // It is a palindrome
}

int main() {
    char input[MAX_LENGTH];
    char processed[MAX_LENGTH];

    printf("Welcome to the Introspective Palindrome Checker!\n");
    printf("A palindrome is a word, phrase, number, or other sequence of characters which reads the same backward as forward.\n");
    printf("Please enter a text for evaluation (max %d characters): ", MAX_LENGTH-1);
    
    fgets(input, sizeof(input), stdin);
    clearNewline(input);
    
    preprocess_string(input, processed);

    printf("You entered: \"%s\"\n", input);
    printf("Processed for palindrome check: \"%s\"\n", processed);

    if (is_palindrome(processed)) {
        printf("\"%s\" is a palindrome!\n", processed);
    } else {
        printf("\"%s\" is not a palindrome.\n", processed);
    }

    // Introspection
    printf("Interesting, isn't it? Palindromes reflect symmetry.\n");
    printf("Perhaps you wish to try more texts, or even ponder about the nature of language and its constructions.\n");

    return 0;
}