//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void to_lower_case(char* str) {
    while (*str) {
        *str = tolower((unsigned char) *str);
        str++;
    }
}

void remove_non_alphanumeric(char* src, char* dest) {
    while (*src) {
        if (isalnum((unsigned char)*src)) {
            *dest = *src;
            dest++;
        }
        src++;
    }
    *dest = '\0'; // Null-terminate the cleaned string
}

int is_palindrome(const char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

void check_palindrome() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("🎉 Welcome to the Amazing Palindrome Checker! 🎉\n");
    printf("Please enter a string for us to check: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character from the input
    input[strcspn(input, "\n")] = 0;

    printf("🔍 Analyzing the string: \"%s\"\n", input);

    to_lower_case(input);
    remove_non_alphanumeric(input, cleaned);

    printf("✅ After cleaning the string, we have: \"%s\"\n", cleaned);

    if (is_palindrome(cleaned)) {
        printf("🎊 Surprise! The string \"%s\" is a palindrome! 🎊\n", input);
    } else {
        printf("😱 Oh no! The string \"%s\" is NOT a palindrome! 😱\n", input);
    }

    printf("Thank you for using the Amazing Palindrome Checker! Goodbye! 👋\n");
}

int main() {
    check_palindrome();
    return 0;
}