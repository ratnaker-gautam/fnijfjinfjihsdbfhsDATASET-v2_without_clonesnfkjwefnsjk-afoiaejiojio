//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
bool is_valid_url_char(char c) {
    return (c >= 'a' && c <= 'z') || 
           (c >= 'A' && c <= 'Z') || 
           (c >= '0' && c <= '9') || 
           (c == '-' || c == '_' || c == '.' || c == '~' || 
            c == '?' || c == '&' || c == '=' || c == '/' || 
            c == ':');
}

// Function to sanitize the URL by removing invalid characters
void sanitize_url(const char *url, char *sanitized_url) {
    int i, j = 0;
    for (i = 0; url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (is_valid_url_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            // Replace invalid character with an underscore
            sanitized_url[j++] = '_';
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized string
}

// Function to prompt the user for a URL input
void prompt_url(char *url) {
    printf("Enter a URL (max %d characters): ", MAX_URL_LENGTH - 1);
    fgets(url, MAX_URL_LENGTH, stdin);
    url[strcspn(url, "\n")] = '\0'; // Remove newline character if present
}

// Main function
int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    // Prompt user for input
    prompt_url(url);

    // Sanitize the URL
    sanitize_url(url, sanitized_url);

    // Print the original and sanitized URL
    printf("Original URL: %s\n", url);
    printf("Sanitized URL: %s\n", sanitized_url);

    // Optional: Write the sanitized URL to a file
    FILE *file = fopen("sanitized_url.txt", "w");
    if (file) {
        fprintf(file, "Sanitized URL: %s\n", sanitized_url);
        fclose(file);
        printf("Sanitized URL saved to sanitized_url.txt\n");
    } else {
        fprintf(stderr, "Error opening file for writing.\n");
    }

    return 0;
}