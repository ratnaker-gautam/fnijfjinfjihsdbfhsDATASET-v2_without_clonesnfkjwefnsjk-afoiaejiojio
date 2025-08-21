//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

// Function to check if a character is alphanumeric
int is_alphanumeric(char c) {
    return (isalnum(c));
}

// Function to convert character to lowercase
char to_lowercase(char c) {
    return tolower(c);
}

// Function that returns the size of the filtered array
int filtered_size(const char *str) {
    int count = 0;
    while (*str) {
        if (is_alphanumeric(*str)) {
            count++;
        }
        str++;
    }
    return count;
}

// Function to create an array of filtered characters
void create_filtered_array(const char *str, char *filtered) {
    while (*str) {
        if (is_alphanumeric(*str)) {
            *filtered++ = to_lowercase(*str);
        }
        str++;
    }
    *filtered = '\0'; // Null-terminate the filtered string
}

// Function to check if the string is a palindrome
int is_palindrome(const char *filtered) {
    int len = strlen(filtered);
    for (int i = 0; i < len / 2; ++i) {
        if (filtered[i] != filtered[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It is a palindrome
}

int main() {
    char input[MAX_SIZE]; 
    char filtered[MAX_SIZE]; 
    printf("Welcome to the Curious C Palindrome Checker!\n");
    printf("Please enter a string: ");
    fgets(input, MAX_SIZE, stdin);
    
    // Removing newline character if present
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0';
    }

    int n = filtered_size(input);
    if (n == 0) {
        printf("No alphanumeric characters found. Cannot check for palindrome.\n");
        return 0;
    }

    create_filtered_array(input, filtered);

    printf("Filtered string for palindrome check: \"%s\"\n", filtered);
    
    if (is_palindrome(filtered)) {
        printf("Yes! The string is a palindrome!\n");
    } else {
        printf("No! The string is not a palindrome!\n");
    }

    printf("Thank you for using the Curious C Palindrome Checker!\n");
    return 0;
}