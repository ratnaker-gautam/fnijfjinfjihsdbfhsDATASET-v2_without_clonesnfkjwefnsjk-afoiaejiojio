//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function to sanitize input by removing unwanted characters
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_SIZE] = {0}; // To store sanitized input
    int index = 0;

    for (int i = 0; i < strlen(input); i++) {
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[index++] = input[i]; // Keep alphanumeric and spaces
        }
    }

    sanitized[index] = '\0'; // Null-terminate the sanitized string
    strcpy(input, sanitized); // Copy back to the original input variable
}

// Function to read input with a max length restriction
void read_input(char *buffer, size_t max_size) {
    if (fgets(buffer, max_size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline character
    }
}

// Main program
int main() {
    char user_input[MAX_INPUT_SIZE];

    printf("Welcome to the User Input Sanitizer!\n");
    printf("Please enter a string (max %d characters):\n", MAX_INPUT_SIZE - 1);

    read_input(user_input, sizeof(user_input));

    printf("\nOriginal Input:\n%s\n", user_input);

    sanitize_input(user_input); // Sanitize the input string

    printf("\nSanitized Input:\n%s\n", user_input);

    // Further processing of the sanitized input can go here
    // For demonstration, we are just echoing the sanitized input
    printf("Processed the sanitized input successfully.\n");

    // Example of processing: Counting words in the sanitized input
    int word_count = 0;
    char *token = strtok(user_input, " ");
    while (token != NULL) {
        word_count++;
        token = strtok(NULL, " ");
    }

    printf("Number of words in the sanitized input: %d\n", word_count);

    // Example of creating a new string that is a reversed version of sanitized input
    char reversed[MAX_INPUT_SIZE];
    int len = strlen(user_input);
    for (int i = 0; i < len; i++) {
        reversed[i] = user_input[len - 1 - i]; // Reverse the string
    }
    reversed[len] = '\0'; // Null-terminate the reversed string

    printf("Reversed Sanitized Input:\n%s\n", reversed);

    // Example of counting the number of vowels in the sanitized input
    int vowel_count = 0;
    for (int i = 0; i < len; i++) {
        char ch = tolower(user_input[i]);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
            vowel_count++;
        }
    }

    printf("Number of vowels in the sanitized input: %d\n", vowel_count);

    // Exit message
    printf("\nThank you for using the User Input Sanitizer!\n");

    return 0;
}