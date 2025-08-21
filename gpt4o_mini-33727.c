//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_SIZE 2048
#define ALLOWED_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;="

void sanitize_url(const char *input_url, char *output_url) {
    // Initialize the output buffer
    output_url[0] = '\0';

    // Copy the scheme if present
    if (strncmp(input_url, "http://", 7) == 0) {
        strcat(output_url, "http://");
        input_url += 7; // Move past the scheme
    } else if (strncmp(input_url, "https://", 8) == 0) {
        strcat(output_url, "https://");
        input_url += 8; // Move past the scheme
    } else if (strncmp(input_url, "ftp://", 6) == 0) {
        strcat(output_url, "ftp://");
        input_url += 6; // Move past the scheme
    }

    // Sanitize the remaining URL
    while (*input_url) {
        if (strchr(ALLOWED_CHARS, *input_url) != NULL) {
            strncat(output_url, input_url, 1);
        } else if (*input_url == ' ') {
            strcat(output_url, "%20"); // Replace spaces with %20
        }
        input_url++;
    }
}

int main() {
    char input_url[MAX_URL_SIZE];
    char sanitized_url[MAX_URL_SIZE];

    printf("Enter a URL to sanitize: ");
    if (fgets(input_url, MAX_URL_SIZE, stdin) == NULL) {
        fprintf(stderr, "Error reading URL.\n");
        return EXIT_FAILURE;
    }

    // Remove the newline character if it exists
    input_url[strcspn(input_url, "\n")] = 0;

    // Sanitize the input URL
    sanitize_url(input_url, sanitized_url);

    printf("Sanitized URL: %s\n", sanitized_url);
    return EXIT_SUCCESS;
}