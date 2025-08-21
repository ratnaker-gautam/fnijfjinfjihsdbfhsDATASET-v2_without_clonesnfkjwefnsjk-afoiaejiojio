//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2083
#define ALLOWED_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;="

// Function to check if a character is allowed in a URL using the allowed characters set
int is_allowed_char(char c) {
    return strchr(ALLOWED_CHARACTERS, c) != NULL;
}

// Function to sanitize the URL by encoding disallowed characters
void sanitize_url(const char *input, char *output) {
    int i, j = 0;
    for (i = 0; input[i] != '\0'; i++) {
        if (is_allowed_char(input[i])) {
            output[j++] = input[i];
        } else {
            j += sprintf(output + j, "%%%02X", (unsigned char)input[i]);
        }
    }
    output[j] = '\0'; // Null terminate the output string
}

// Function to display the sanitized URL
void display_sanitized_url(const char *original, const char *sanitized) {
    printf("Original URL:\n%s\n", original);
    printf("Sanitized URL:\n%s\n", sanitized);
}

// Main function to execute the sanitizer
int main() {
    char original_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Allocate space for potential encoding

    printf("Welcome to the Peaceful URL Sanitizer\n");
    printf("Please enter a URL to sanitize (max %d characters):\n", MAX_URL_LENGTH - 1);
    if (fgets(original_url, sizeof(original_url), stdin) != NULL) {
        // Removing the newline character if present
        original_url[strcspn(original_url, "\n")] = '\0';

        // Check if the length of the input URL is within the limit
        if (strlen(original_url) >= MAX_URL_LENGTH) {
            printf("The input URL exceeds the maximum length. Please try again.\n");
            return 1;
        }

        // Call the sanitize function to clean the URL
        sanitize_url(original_url, sanitized_url);

        // Now displaying the result in a peaceful manner
        display_sanitized_url(original_url, sanitized_url);
    }

    printf("Thank you for using the Peaceful URL Sanitizer. Go forth with sanitized URLs!\n");
    return 0;
}