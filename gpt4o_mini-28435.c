//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function declarations
void clear_buffer(void);
char* to_lowercase(char* str);
int is_palindrome(const char* str);

int main() {
    char input[100];
    char* ptr;

    // Loop until the user decides to quit
    while (1) {
        printf("Welcome to the C Palindrome Checker!\n");
        printf("Please enter a string (or type 'quit' to exit): ");
        
        // Read user input
        fgets(input, sizeof(input), stdin);
        ptr = strchr(input, '\n'); // Remove the newline character
        if (ptr) {
            *ptr = '\0';
        }

        // Exit condition
        if (strcmp(input, "quit") == 0) {
            printf("Exiting the program. Thank you for using the Palindrome Checker!\n");
            break;
        }

        // Process the input string to check for palindrome
        char *lowercase_input = to_lowercase(input);
        if (is_palindrome(lowercase_input)) {
            printf("\"%s\" is a palindrome!\n\n", input);
        } else {
            printf("\"%s\" is not a palindrome.\n\n", input);
        }
    }
    return 0;
}

// Function to remove any characters that are not alphabetic or numeric and convert to lowercase
char* to_lowercase(char* str) {
    static char cleaned[100];
    int j = 0;

    for (int i = 0; i < strlen(str); i++) {
        if (isalnum(str[i])) { // Check if character is alphanumeric
            cleaned[j++] = tolower(str[i]);
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
    return cleaned;
}

// Function to check if the given string is a palindrome
int is_palindrome(const char* str) {
    int len = strlen(str);

    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to clear input buffer (not actually used in this program but kept for reference)
void clear_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Discard input until end of line
}