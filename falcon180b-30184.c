//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: lively
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

// Function to remove non-alphanumeric characters and convert to lowercase
void clean_string(char* str) {
    int i = 0;
    char clean[MAX_LENGTH];

    while (*str) {
        if (isalnum(*str)) {
            clean[i++] = tolower(*str);
        }
        str++;
    }
    clean[i] = '\0';
    strcpy(str, clean);
}

// Function to check if a string is a palindrome
int is_palindrome(char* str) {
    int i, j;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input[MAX_LENGTH];
    int is_palindrome_result;

    // Get input from user
    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, MAX_LENGTH, stdin);

    // Clean the input string
    clean_string(input);

    // Check if the input string is a palindrome
    is_palindrome_result = is_palindrome(input);

    // Print the result
    if (is_palindrome_result) {
        printf("%s is a palindrome!\n", input);
    } else {
        printf("%s is not a palindrome.\n", input);
    }

    return 0;
}