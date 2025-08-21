//Falcon-180B DATASET v1.0 Category: Educational ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum length of a string
#define MAX_LENGTH 100

// Function prototypes
void generate_random_string(char *str, int length);
bool is_palindrome(const char *str);

int main() {
    char input_string[MAX_LENGTH];
    char reversed_string[MAX_LENGTH];
    int length;

    // Prompt the user to enter a string
    printf("Enter a string: ");
    fgets(input_string, MAX_LENGTH, stdin);

    // Remove the newline character at the end of the string
    input_string[strcspn(input_string, "\n")] = '\0';

    // Get the length of the input string
    length = strlen(input_string);

    // Generate a random string of the same length
    generate_random_string(reversed_string, length);

    // Check if the reversed string is a palindrome
    if (is_palindrome(reversed_string)) {
        printf("The reversed string is a palindrome.\n");
    } else {
        printf("The reversed string is not a palindrome.\n");
    }

    return 0;
}

// Generates a random string of the given length
void generate_random_string(char *str, int length) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    for (int i = 0; i < length; i++) {
        str[i] = charset[rand() % strlen(charset)];
    }
    str[length] = '\0';
}

// Checks if a string is a palindrome
bool is_palindrome(const char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i]!= str[length - i - 1]) {
            return false;
        }
    }
    return true;
}