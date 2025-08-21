//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* 
   A C Program to Check for Palindromes
   Authored in a style akin to the legendary Donald Knuth.
   In a quest to understand the beauty of words, let us embark upon 
   this simple yet profound journey of palindrome discovery.
*/

/* Function Prototypes */
void to_lowercase(char *str);
int is_palindrome(const char *str);
void strip_non_alphanumeric(char *source, char *dest);
void print_result(const char *str, int result);

/* The main function drives the program */
int main(void) {
    char input[256]; // Buffer to hold user input
    char processed[256]; // Buffer to hold the processed, stripped, and lowercased string

    printf("Welcome to the Palindrome Checker!\n");
    printf("Enter a string to check if it is a palindrome:\n");
    
    // Read user input, ensuring we don't overflow the buffer
    if (fgets(input, sizeof(input), stdin)) {
        // Process the input string
        strip_non_alphanumeric(input, processed);
        to_lowercase(processed);
        
        // Check if the processed string is a palindrome
        int result = is_palindrome(processed);
        print_result(processed, result);
    } else {
        printf("Error reading input!\n");
    }
    
    return 0; // Successful exit of the program
}

/* 
   Function to convert a string to lowercase.
   This function takes a pointer to the string and modifies it in-place.
*/
void to_lowercase(char *str) {
    for (size_t i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

/* 
   Function to check if a string is a palindrome.
   A palindrome reads the same backward as forward.
   Returns 1 if it is a palindrome, otherwise returns 0.
*/
int is_palindrome(const char *str) {
    size_t len = strlen(str);
    for (size_t i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It is a palindrome
}

/* 
   Function to strip out non-alphanumeric characters from the input string.
   The resulting characters are copied into the destination string.
*/
void strip_non_alphanumeric(char *source, char *dest) {
    size_t j = 0; // Index for the destination string
    for (size_t i = 0; source[i] != '\0'; i++) {
        if (isalnum((unsigned char)source[i])) { // Check if alphanumeric
            dest[j++] = source[i]; // Copy valid character
        }
    }
    dest[j] = '\0'; // Null-terminate the destination string
}

/* 
   Function to print the result of the palindrome check.
   It provides feedback to the user based on the outcome.
*/
void print_result(const char *str, int result) {
    // Determine the nature of the input and provide output accordingly
    if (result) {
        printf("The string '%s' is a palindrome!\n", str);
    } else {
        printf("The string '%s' is not a palindrome.\n", str);
    }
}