//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to check if a string is palindrome
int is_palindrome(char *str, int length) {
    int start = 0;
    int end = length - 1;

    // Iterate through string from start and end indices
    while (start < end) {
        // Check for case sensitivity
        if (isalpha(str[start]) && isalpha(str[end])) {
            // If characters do not match, return false
            if (tolower(str[start]) != tolower(str[end])) {
                return 0;
            }
        }

        // Increment start index and decrement end index
        start++;
        end--;
    }

    // If all characters match, return true
    return 1;
}

// Function to read a string from user input
void read_string(char *str, int max_length) {
    int i = 0;
    char ch;

    // Read characters until max_length is reached or newline is entered
    while (i < max_length && (ch = getchar()) != '\n') {
        str[i++] = ch;
    }

    // Add null terminator to the end of the string
    str[i] = '\0';
}

int main() {
    char str[MAX_LENGTH];
    int length;

    // Read a string from user input
    read_string(str, MAX_LENGTH);

    // Calculate the length of the string
    length = strlen(str);

    // Check if the string is a palindrome
    if (is_palindrome(str, length)) {
        printf("%s is a palindrome\n", str);
    } else {
        printf("%s is not a palindrome\n", str);
    }

    return 0;
}