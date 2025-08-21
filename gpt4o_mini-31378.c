//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to sanitize the URL
void sanitize_url_recursive(char *url, int pos) {
    // Base case: if we've checked the whole string
    if (url[pos] == '\0') {
        return;
    }

    // Check if the character is allowed in URLs
    if (!isalnum(url[pos]) && url[pos] != '-' && url[pos] != '_' &&
        url[pos] != '.' && url[pos] != '~' && url[pos] != ':' &&
        url[pos] != '/' && url[pos] != '?' && url[pos] != '#' &&
        url[pos] != '[' && url[pos] != ']' && url[pos] != '@' &&
        url[pos] != '!' && url[pos] != '$' && url[pos] != '&' &&
        url[pos] != '(' && url[pos] != ')' && url[pos] != '*' &&
        url[pos] != '+' && url[pos] != ',' && url[pos] != ';' &&
        url[pos] != '=') {
        
        // Shift the rest of the string left to remove the invalid char
        for (int i = pos; url[i] != '\0'; i++) {
            url[i] = url[i + 1];
        }
        
        // Recursively process the same position since the string has shifted
        sanitize_url_recursive(url, pos);
    } else {
        // Move to the next character
        sanitize_url_recursive(url, pos + 1);
    }
}

// Function to initiate the sanitization process and handle user input
void handle_url_input() {
    char url[MAX_URL_LENGTH];

    while (1) {
        printf("Enter a URL to sanitize (or type 'exit' to quit): ");
        fgets(url, sizeof(url), stdin);
        
        // Remove newline character at the end of input
        url[strcspn(url, "\n")] = 0;

        if (strcmp(url, "exit") == 0) {
            printf("Exiting...\n");
            break;
        }

        char original[MAX_URL_LENGTH];
        strcpy(original, url);

        // Sanitize the URL recursively
        sanitize_url_recursive(url, 0);

        printf("Original URL: %s\n", original);
        printf("Sanitized URL: %s\n", url);
    }
}

int main() {
    handle_url_input();
    return 0;
}