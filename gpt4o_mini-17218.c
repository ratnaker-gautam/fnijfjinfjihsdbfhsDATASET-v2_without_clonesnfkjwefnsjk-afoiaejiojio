//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH 2048

// Function to clean and sanitize the URL
void sanitize_url(const char *input_url, char *output_url) {
    int j = 0; // Output index

    // Iterate through each character in the input URL
    for (int i = 0; input_url[i] != '\0'; i++) {
        char ch = input_url[i];

        // Check for spaces or harmful characters
        if (isspace(ch) || ch == '"' || ch == '<' || ch == '>' || ch == '\'' || ch == '|' || ch == '^') {
            continue; // Skip these characters
        }

        // Convert to lowercase
        if (isalpha(ch)) {
            ch = tolower(ch);
        }

        // Add sanitized character to output URL
        output_url[j++] = ch;

        // Prevent buffer overflow
        if (j >= SANITIZED_URL_LENGTH - 1) {
            break;
        }
    }

    // Null-terminate the sanitized URL
    output_url[j] = '\0';
}

// Function to read a URL from user input
void read_url(char *url) {
    printf("Enter URL: ");
    if (fgets(url, MAX_URL_LENGTH, stdin) != NULL) {
        // Remove trailing newline character if present
        size_t len = strlen(url);
        if (len > 0 && url[len - 1] == '\n') {
            url[len - 1] = '\0';
        }
    } else {
        fprintf(stderr, "Error reading URL input.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to display the sanitized URL
void display_sanitized_url(const char *sanitized_url) {
    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    // Read the URL from the user
    read_url(input_url);

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);

    // Display the sanitized URL
    display_sanitized_url(sanitized_url);

    return 0;
}