//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define VALID_URL_CHARACTERS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

/* Function Declarations */
char *sanitize_url(const char *url);
int is_valid_character(char c);
void to_lowercase(char *str);

int main() {
    char url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(url, MAX_URL_LENGTH, stdin) != NULL) {
        // Remove the newline character
        url[strcspn(url, "\n")] = 0;

        char *sanitized_url = sanitize_url(url);
        printf("Sanitized URL: %s\n", sanitized_url);

        free(sanitized_url);
    } else {
        fprintf(stderr, "Error reading URL input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

/* Function to sanitize URL */
char *sanitize_url(const char *url) {
    size_t length = strlen(url);
    char *sanitized = malloc(MAX_URL_LENGTH);
    if (sanitized == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    size_t sanitized_index = 0;
    for (size_t i = 0; i < length; i++) {
        char c = url[i];
        if (is_valid_character(c)) {
            sanitized[sanitized_index++] = c;
        } else {
            // Replace invalid characters with escape sequences
            if (sanitized_index + 3 < MAX_URL_LENGTH) {  // Ensure there's space
                snprintf(&sanitized[sanitized_index], 4, "%%%02X", (unsigned char)c);
                sanitized_index += 3; // Length of "%%XX"
            }
        }
    }
    sanitized[sanitized_index] = '\0'; // Null-terminate the string

    return sanitized;
}

/* Function to check if a character is valid for a URL */
int is_valid_character(char c) {
    return strchr(VALID_URL_CHARACTERS, c) != NULL || isalnum(c);
}

/* Function to convert string to lowercase (if needed) */
void to_lowercase(char *str) {
    for (char *p = str; *p; p++) {
        *p = tolower(*p);
    }
}