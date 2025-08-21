//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function prototypes
void get_input(char *str, int max_len);
int is_palindrome(const char *str);
void remove_spaces_and_lowercase(const char *input, char *output);
int compare_strings(const char *str1, const char *str2);

// Main function
int main() {
    char input[MAX_LENGTH];
    char processed_string[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string (max %d characters):\n", MAX_LENGTH - 1);
    get_input(input, MAX_LENGTH);

    remove_spaces_and_lowercase(input, processed_string);

    if (is_palindrome(processed_string)) {
        printf("\"%s\" is a palindrome!\n", input);
    } else {
        printf("\"%s\" is not a palindrome!\n", input);
    }

    return 0;
}

// Function to get input from the user
void get_input(char *str, int max_len) {
    // Use fgets to read a line of input
    if (fgets(str, max_len, stdin) != NULL) {
        // Remove newline character if present
        str[strcspn(str, "\n")] = 0; 
    }
}

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    // Two pointers - one at the start and one at the end
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // It is a palindrome
}

// Function to remove spaces and convert to lowercase
void remove_spaces_and_lowercase(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isspace(input[i])) { // Check if the character is not a space
            output[j++] = tolower(input[i]); // Convert to lowercase
        }
    }
    output[j] = '\0'; // Null-terminate the processed string
}

// Optional function to compare two strings (if needed)
int compare_strings(const char *str1, const char *str2) {
    return strcmp(str1, str2);
}