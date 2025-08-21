//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LENGTH 2048

// Function to sanitize URL by replacing unsafe characters
void sanitize_url(const char *input_url, char *sanitized_url) {
    const char *unsafe_chars = " \"<>#%{}|\\^~[]`";
    char *output_ptr = sanitized_url;

    for (const char *ptr = input_url; *ptr != '\0'; ptr++) {
        if (strchr(unsafe_chars, *ptr) != NULL) {
            // Encode unsafe characters to %HEX format
            sprintf(output_ptr, "%%%02X", (unsigned char)*ptr);
            output_ptr += 3; // Move the pointer by 3 spaces
        } else {
            // If safe character, copy it as is
            *output_ptr++ = *ptr;
        }
    }
    *output_ptr = '\0'; // Null-terminate the sanitized URL
}

// Function to validate if the URL starts with a valid scheme
bool is_valid_scheme(const char *url) {
    return strncmp(url, "http://", 7) == 0 || strncmp(url, "https://", 8) == 0;
}

// Function to read a URL from the user
void get_user_input(char *url) {
    printf("Enter the URL to sanitize: ");
    fgets(url, MAX_LENGTH - 1, stdin);
    // Remove newline character
    url[strcspn(url, "\n")] = 0; 
}

// Function to print the sanitized URL
void print_sanitized_url(const char *original_url, const char *sanitized_url) {
    printf("\nOriginal URL: %s\n", original_url);
    printf("Sanitized URL: %s\n", sanitized_url);
}

// Main function
int main() {
    char url[MAX_LENGTH];
    char sanitized_url[MAX_LENGTH];

    // Get user input
    get_user_input(url);

    // Validate URL scheme
    if (is_valid_scheme(url)) {
        // Sanitize the URL
        sanitize_url(url, sanitized_url);
        // Print the sanitized URL
        print_sanitized_url(url, sanitized_url);
    } else {
        printf("Invalid URL. Please ensure it starts with 'http://' or 'https://'.\n");
    }

    return 0;
}