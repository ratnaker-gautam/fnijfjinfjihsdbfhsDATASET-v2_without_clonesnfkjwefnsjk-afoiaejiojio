//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is safe
int is_safe_char(char c) {
    return isalnum(c) || strchr("-._~:/?#[]@!$&'()*+,;=", c) != NULL;
}

// Function to sanitize a URL by replacing unsafe characters with '%XX' format
void sanitize_url(const char *url, char *output) {
    char *ptr = output;
    unsigned char hex[4]; // To hold the hex representation of the character

    while (*url) {
        if (is_safe_char(*url)) {
            *ptr++ = *url; // If it's a safe character, copy it to output
        } else {
            // If it's unsafe, convert it to '%XX' format
            sprintf((char *)hex, "%%%02X", *url);
            strcat(ptr, (char *)hex);
            ptr += 3; // Move the pointer past the '%XX' representation
        }
        url++;
    }
    *ptr = '\0'; // Null-terminate the output string
}

// Function to validate and sanitize the URL
int validate_and_sanitize_url(const char *url, char *sanitized_url) {
    if (!url || strlen(url) > MAX_URL_LENGTH) {
        fprintf(stderr, "Error: Invalid URL.\n");
        return 0; // Invalid URL
    }

    sanitize_url(url, sanitized_url);
    return 1; // Successful sanitization
}

// Function to demonstrate the URL sanitizer
void demo_url_sanitizer() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Buffer for the sanitized URL

    printf("Enter a URL to sanitize: ");
    fgets(url, MAX_URL_LENGTH, stdin);
    url[strcspn(url, "\n")] = 0; // Remove the newline character

    if (validate_and_sanitize_url(url, sanitized_url)) {
        printf("Original URL: %s\n", url);
        printf("Sanitized URL: %s\n", sanitized_url);
    }
}

void usage() {
    printf("Usage: ./url_sanitizer\n");
    printf("Enter a URL and it will be sanitized.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 1) {
        usage();
        return EXIT_FAILURE;
    }

    demo_url_sanitizer(); // Run the demo for sanitizing URLs
    return EXIT_SUCCESS;
}