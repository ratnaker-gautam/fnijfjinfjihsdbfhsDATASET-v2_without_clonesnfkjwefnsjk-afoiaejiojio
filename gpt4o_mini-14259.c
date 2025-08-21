//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Function prototypes
bool contains_special_characters(const char *str);
void sanitize_input(char *input);
void get_sanitized_input(char *buffer, size_t size);
void print_greeting_message(const char *name);

#define MAX_INPUT_SIZE 256

int main() {
    char name[MAX_INPUT_SIZE];

    // Get sanitized user input
    get_sanitized_input(name, MAX_INPUT_SIZE);

    // Print a greeting message
    print_greeting_message(name);
    
    return 0;
}

// Function to check if input contains any special characters
bool contains_special_characters(const char *str) {
    // Define a list of special characters
    const char *special_characters = "!@#$%^&*()_+[]{}|;':\",.<>?`~";
    
    // Check each character in the input string
    while (*str) {
        if (strchr(special_characters, *str) != NULL) {
            return true; // Found a special character
        }
        str++;
    }
    return false; // No special characters found
}

// Function to sanitize input by replacing special characters
void sanitize_input(char *input) {
    char temp[MAX_INPUT_SIZE];
    int j = 0;

    // Replace special characters with underscores
    for (int i = 0; input[i] != '\0'; i++) {
        if (contains_special_characters(&input[i])) {
            temp[j++] = '_'; // Replace with underscore
        } else {
            temp[j++] = input[i]; // Keep the original character
        }
    }
    temp[j] = '\0'; // Null terminate the sanitized string
    strcpy(input, temp); // Copy the sanitized string back to input
}

// Function to read user input and sanitize it
void get_sanitized_input(char *buffer, size_t size) {
    printf("Enter your name (special characters will be replaced with underscores): ");
    
    // Read user input
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove newline character if it's in the input
        buffer[strcspn(buffer, "\n")] = '\0';

        // Sanitize the input
        sanitize_input(buffer);
    } else {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to print a greeting message
void print_greeting_message(const char *name) {
    printf("Hello, %s! Welcome to our program.\n", name);
}