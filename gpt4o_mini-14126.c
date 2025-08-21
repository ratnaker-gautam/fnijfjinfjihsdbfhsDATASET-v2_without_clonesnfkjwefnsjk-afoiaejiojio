//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH 4096

// Function to check if a character is safe in a URL
int is_safe_character(char c) {
    // Allow alphanumeric characters and a few special characters
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~');
}

// Function to sanitize the URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    char *ptr = sanitized_url;
    
    // Prepend the scheme if missing (http)
    if (strncmp(input_url, "http://", 7) != 0 && strncmp(input_url, "https://", 8) != 0) {
        ptr += sprintf(ptr, "http://");
    }

    // Process each character in the input URL
    const char *input_ptr = input_url;
    while (*input_ptr != '\0' && (ptr - sanitized_url) < SANITIZED_URL_LENGTH - 1) {
        if (is_safe_character(*input_ptr)) {
            *ptr++ = *input_ptr; // Copy safe characters
        } else {
            // If not a safe character, encode it
            ptr += sprintf(ptr, "%%%02X", (unsigned char)*input_ptr);
        }
        input_ptr++;
    }

    *ptr = '\0'; // Null-terminate the sanitized URL
}

// Function to read the URL from the user
void read_url(char *url) {
    printf("Please enter a URL to be sanitized (up to %d characters): ", MAX_URL_LENGTH);
    if (fgets(url, MAX_URL_LENGTH, stdin) != NULL) {
        // Remove the newline character from the end if it exists
        size_t len = strlen(url);
        if (len > 0 && url[len - 1] == '\n') {
            url[len - 1] = '\0';
        }
    }
}

// Helper function to display the result
void display_result(const char *original_url, const char *sanitized_url) {
    printf("\nOriginal URL:  %s\n", original_url);
    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    // Declare the URL buffers
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    // Welcome message
    printf("Welcome to the URL Sanitizer!\n");
    printf("This program helps you sanitize URLs to ensure they are safe to use.\n\n");

    // Read the URL from the user
    read_url(input_url);

    // Sanitize the input URL
    sanitize_url(input_url, sanitized_url);

    // Display the original and sanitized URLs
    display_result(input_url, sanitized_url);

    // Thank you message
    printf("\nThank you for using the URL Sanitizer!\n");
    printf("We hope your URLs are now safe and secure. Happy browsing!\n");

    return 0;
}