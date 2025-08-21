//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to check if a character is alphanumeric
int is_alphanumeric(char c) {
    return (isalnum(c));
}

// Function to convert characters to lowercase
char to_lowercase(char c) {
    return tolower(c);
}

// Function to remove non-alphanumeric characters and create a filtered string
void filter_string(const char *input, char *filtered) {
    int j = 0;
    for(int i = 0; input[i] != '\0'; i++) {
        if(is_alphanumeric(input[i])) {
            filtered[j++] = to_lowercase(input[i]);
        }
    }
    filtered[j] = '\0'; // Null-terminate the filtered string
}

// Function to check if the filtered string is a palindrome
int is_palindrome(const char *filtered) {
    int left = 0;
    int right = strlen(filtered) - 1;

    while(left < right) {
        if(filtered[left] != filtered[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    
    return 1; // It is a palindrome
}

// Function to get a string from the user
void get_user_input(char *input) {
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove the trailing newline character if it's present
    size_t len = strlen(input);
    if(len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
}

// Main function
int main() {
    char input[MAX_LENGTH];
    char filtered[MAX_LENGTH];

    // Get user input
    get_user_input(input);

    // Filter the string to remove non-alphanumeric characters
    filter_string(input, filtered);

    // Check if the filtered string is a palindrome
    if(is_palindrome(filtered)) {
        printf("\"%s\" is a palindrome.\n", input);
    } else {
        printf("\"%s\" is not a palindrome.\n", input);
    }

    return 0;
}