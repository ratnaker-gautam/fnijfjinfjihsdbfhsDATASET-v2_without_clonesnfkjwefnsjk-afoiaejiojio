//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_STR_LEN 256

// Function to check if a string contains only digits
int is_digits(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a string contains only letters
int is_letters(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isalpha(str[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a string contains only alphanumeric characters
int is_alphanumeric(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isalnum(str[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to sanitize a string by removing all non-alphanumeric characters
void sanitize_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (!isalnum(str[i])) {
            str[i] = '\0';
        }
    }
}

int main() {
    char input[MAX_STR_LEN];

    printf("Enter a string: ");
    fgets(input, MAX_STR_LEN, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Sanitize the input string
    sanitize_string(input);

    // Check if the input string is valid
    if (strlen(input) == 0) {
        printf("Invalid input: Empty string\n");
        return 1;
    } else if (!is_alphanumeric(input)) {
        printf("Invalid input: Contains non-alphanumeric characters\n");
        return 1;
    }

    // Print the sanitized string
    printf("Sanitized string: %s\n", input);

    return 0;
}