//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SAFE_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

// Function to check if a character is safe for a URL
int is_safe_char(char c) {
    return strchr(SAFE_CHARS, c) != NULL;
}

// Function to sanitize the input URL
void sanitize_url(const char *input_url, char *cleaned_url) {
    int j = 0; // Index for cleaned_url
    for (int i = 0; i < strlen(input_url); i++) {
        if (is_safe_char(input_url[i])) {
            cleaned_url[j++] = input_url[i];
        }
    }
    cleaned_url[j] = '\0'; // Null-terminate the cleaned URL
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Welcome to the URL Sanitizer!\n");
    printf("Please enter a URL (max %d characters):\n", MAX_URL_LENGTH - 1);
    
    // Get input from user
    if (fgets(input_url, sizeof(input_url), stdin) != NULL) {
        // Remove newline character, if present
        input_url[strcspn(input_url, "\n")] = 0;

        // Validate input URL length
        if (strlen(input_url) >= MAX_URL_LENGTH) {
            printf("Error: URL exceeds maximum length of %d characters.\n", MAX_URL_LENGTH - 1);
            return 1;
        }

        // Sanitize the URL
        sanitize_url(input_url, sanitized_url);

        // Display the results
        printf("Original URL: %s\n", input_url);
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        printf("Error reading URL input. Please try again.\n");
        return 1;
    }

    return 0;
}