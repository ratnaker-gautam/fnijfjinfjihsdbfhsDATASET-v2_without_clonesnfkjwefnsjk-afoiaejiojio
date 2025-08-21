//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_BUFFER_SIZE 4096

// Function to determine if a character is a valid URL character
bool is_valid_url_char(char c) {
    // Valid characters: alphanumeric, -, _, ., ~, :, /, ?, #, [, ], @
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
            c == ':' || c == '/' || c == '?' || c == '#' || c == '[' ||
            c == ']' || c == '@');
}

// Function to sanitize the URL
void sanitize_url(const char *url, char *sanitized_url) {
    strcpy(sanitized_url, ""); // Clear the sanitized URL

    // For each character in the URL, check if it is valid
    for (int i = 0; url[i] != '\0' && i < MAX_URL_LENGTH; i++) {
        if (is_valid_url_char(url[i])) {
            strncat(sanitized_url, &url[i], 1);  // Append valid character
        } else {
            // If character is invalid, replace it with an underscore
            strncat(sanitized_url, "_", 1);
        }
    }
}

void prompt_input(char *url) {
    printf("Enter a URL to sanitize (Max %d characters): ", MAX_URL_LENGTH);
    fgets(url, MAX_URL_LENGTH, stdin);
    // Remove newline character from input
    url[strcspn(url, "\n")] = 0;
}

int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_BUFFER_SIZE];

    // Maze of functions to manage the URL sanitization process
    printf("Welcome to the Magical URL Sanitizer!");

    // Loop until the user decides to exit
    while (true) {
        prompt_input(url);

        // Check if the user wants to exit
        if (strcasecmp(url, "exit") == 0) {
            printf("Exiting the Magical URL Sanitizer. Farewell!\n");
            break;
        }

        // Sanitize the input URL
        sanitize_url(url, sanitized_url);

        // Display the sanitized URL
        printf("Sanitized URL: %s\n\n", sanitized_url);
    }

    return 0;
}