//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to sanitize a URL by allowing only certain characters
void sanitize_url(const char *input, char *output) {
    const char *allowed_chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_.~:/?#@!$&'()*+,;=";
    int i, j = 0;
    
    for (i = 0; input[i] != '\0'; i++) {
        if (strchr(allowed_chars, input[i]) != NULL) {
            output[j++] = input[i];
        } else {
            sprintf(output + j, "%%%02X", (unsigned char)input[i]);
            j += 3; // accounting for the three characters: '%', two hex digits
        }
    }
    output[j] = '\0'; // Null-terminate the output
}

// Function to convert a relative URL to an absolute URL
void convert_to_absolute_url(const char *base, const char *relative, char *absolute) {
    // Assume base URL ends with / for simplicity
    snprintf(absolute, MAX_URL_LENGTH, "%s%s", base, relative);
}

// Main function that drives the sanitizer
int main() {
    char base_url[MAX_URL_LENGTH] = "http://example.com/";
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];
    char absolute_url[MAX_URL_LENGTH];

    printf("Welcome to the URL Sanitizer!\n");
    printf("Enter a URL: ");
    fgets(input_url, sizeof(input_url), stdin);
    
    // Remove newline character if it exists
    input_url[strcspn(input_url, "\n")] = '\0';

    // Display the original input
    printf("\nOriginal URL: %s\n", input_url);

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);
    printf("Sanitized URL: %s\n", sanitized_url);

    // Check if the URL is relative and convert to absolute if necessary
    if (strncmp(sanitized_url, "http://", 7) != 0 && strncmp(sanitized_url, "https://", 8) != 0) {
        convert_to_absolute_url(base_url, sanitized_url, absolute_url);
        printf("Converted to Absolute URL: %s\n", absolute_url);
    } else {
        printf("The URL is already absolute.\n");
    }

    printf("\nThank you for using the URL Sanitizer!\n");
    return 0;
}