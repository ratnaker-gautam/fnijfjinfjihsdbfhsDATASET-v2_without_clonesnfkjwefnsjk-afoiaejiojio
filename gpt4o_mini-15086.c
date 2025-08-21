//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    // Valid characters are alphanumeric, and some special characters
    return (isalnum(c) || strchr("-_.~!*'();:@&=+$,/?#[]", c) != NULL);
}

// Function to sanitize a URL
char* sanitize_url(const char* url) {
    if (url == NULL) {
        return NULL;
    }

    size_t length = strlen(url);
    if (length > MAX_URL_LENGTH) {
        fprintf(stderr, "Error: URL exceeds maximum length of %d characters.\n", MAX_URL_LENGTH);
        return NULL;
    }

    // Allocate memory for the sanitized URL
    char* sanitized = (char*)malloc((length * 3 + 1) * sizeof(char));  // Each character might be percent-encoded
    if (sanitized == NULL) {
        perror("Error allocating memory");
        return NULL;
    }

    char* p = sanitized;
    for (size_t i = 0; i < length; i++) {
        if (is_valid_url_char(url[i])) {
            *p++ = url[i];
        } else {
            // Percent-encode invalid characters
            sprintf(p, "%%%02X", (unsigned char)url[i]);
            p += 3;
        }
    }
    *p = '\0';  // Null-terminate the string
    return sanitized;
}

// Function to validate the structure of a URL
int validate_url_structure(const char* url) {
    // Basic URL validation
    if (strncmp(url, "http://", 7) != 0 && strncmp(url, "https://", 8) != 0) {
        return 0; // Invalid scheme
    }
    // Further detailed validation can be added here
    return 1; // Assume valid for this simple example
}

// Main function to handle input and display sanitized URL
int main() {
    char url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize (max length %d): ", MAX_URL_LENGTH);
    if (fgets(url, sizeof(url), stdin) != NULL) {
        size_t len = strlen(url);
        if (len > 0 && url[len - 1] == '\n') {
            url[len - 1] = '\0'; // Remove newline character
        }

        if (!validate_url_structure(url)) {
            fprintf(stderr, "Error: URL structure is invalid.\n");
            return EXIT_FAILURE;
        }

        char* sanitized_url = sanitize_url(url);
        if (sanitized_url) {
            printf("Sanitized URL: %s\n", sanitized_url);
            free(sanitized_url);
        } else {
            fprintf(stderr, "Error sanitizing the URL.\n");
            return EXIT_FAILURE;
        }
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}