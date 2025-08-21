//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 2048

// List of forbidden characters in URLs
const char forbidden_chars[] = "<>\"'{}|\\^~#[%]";
const char *special_chars = " :/?#@!$&'()*+,;=";

// Function to check if a character is a forbidden character
int is_forbidden(char c) {
    return strchr(forbidden_chars, c) != NULL;
}

// Function to sanitize a URL
void sanitize_url(const char *url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; url[i] != '\0' && j < BUFFER_SIZE - 1; ++i) {
        char c = url[i];
        if (is_forbidden(c)) {
            continue; // Skip forbidden characters
        }
        // Encode special characters using percent encoding
        if (strchr(special_chars, c)) {
            snprintf(sanitized_url + j, BUFFER_SIZE - j, "%%%02X", (unsigned char)c);
            j += 3; // Move past the 3 new characters
        } else {
            sanitized_url[j++] = c; // Copy allowed characters
        }
    }
    sanitized_url[j] = '\0';
}

// Function to read URL and sanitize it
void read_and_sanitize_url() {
    char url[BUFFER_SIZE];
    char sanitized_url[BUFFER_SIZE];
    
    printf("Enter a URL to sanitize: ");
    if (fgets(url, sizeof(url), stdin) != NULL) {
        // Remove the newline character from fgets input
        url[strcspn(url, "\n")] = 0;
        sanitize_url(url, sanitized_url);
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        printf("Error reading input.\n");
    }
}

// Main function
int main() {
    char choice;
    do {
        read_and_sanitize_url();
        printf("Do you want to sanitize another URL? (y/n): ");
        choice = getchar();
        getchar(); // Consume the newline character left in the buffer
    } while (choice == 'y' || choice == 'Y');

    printf("Exiting the URL sanitizer program.\n");
    return 0;
}