//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to remove non-alphanumeric characters and convert to lowercase
void clean_string(const char *input, char *output) {
    int j = 0;
    for(int i = 0; input[i] != '\0'; i++) {
        if(isalnum(input[i])) {
            output[j++] = tolower(input[i]);
        }
    }
    output[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a given string is a palindrome
int is_palindrome(const char *string) {
    int length = strlen(string);
    for(int i = 0; i < length / 2; i++) {
        if(string[i] != string[length - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Main function to execute the palindrome checker
int main() {
    char input[MAX_LENGTH];
    char cleaned_input[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string (up to %d characters): ", MAX_LENGTH - 1);
    
    // Read user input
    if(fgets(input, MAX_LENGTH, stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return 1; // Return with error code
    }

    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    // Clean the input string
    clean_string(input, cleaned_input);
    
    // Check if the cleaned string is a palindrome
    if(is_palindrome(cleaned_input)) {
        printf("The input \"%s\" is a palindrome!\n", input);
    } else {
        printf("The input \"%s\" is not a palindrome.\n", input);
    }

    // Additional functionality: Count and display character frequencies
    int freq[256] = {0}; // Frequency array for ASCII characters
    for (int i = 0; cleaned_input[i] != '\0'; i++) {
        freq[(int)cleaned_input[i]]++;
    }

    printf("\nCharacter frequencies in the cleaned input:\n");
    for (int i = 0; i < 256; i++) {
        if(freq[i] > 0) {
            printf("'%c': %d\n", (char)i, freq[i]);
        }
    }

    // Closing message
    printf("\nThank you for using the Palindrome Checker!\n");
    return 0; // Successful termination
}