//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH (MAX_URL_LENGTH * 3) // In the worst case, each character can be encoded with %XX

// Function prototypes
void sanitize_url(const char *url, char *sanitized_url);
int is_safe_character(char c);
void encode_character(char c, char *buffer, int *index);

// Main function to interact with the user
int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(url, MAX_URL_LENGTH, stdin) != NULL) {
        url[strcspn(url, "\n")] = '\0'; // Remove newline character
    } else {
        fprintf(stderr, "Error reading URL input.\n");
        return EXIT_FAILURE;
    }

    sanitize_url(url, sanitized_url);
    printf("Sanitized URL: %s\n", sanitized_url);

    return EXIT_SUCCESS;
}

// Function to sanitize the URL
void sanitize_url(const char *url, char *sanitized_url) {
    int index = 0;
    int length = strlen(url);

    for (int i = 0; i < length; i++) {
        char c = url[i];
        if (is_safe_character(c)) {
            sanitized_url[index++] = c;
        } else {
            encode_character(c, sanitized_url, &index);
        }
    }
    sanitized_url[index] = '\0'; // Null-terminate sanitized URL
}

// Checks if a character is safe
int is_safe_character(char c) {
    return isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~';
}

// Encodes a character by replacing it with its percent-encoded representation
void encode_character(char c, char *buffer, int *index) {
    // Use snprintf to safely format the encoded character
    *index += snprintf(&buffer[*index], SANITIZED_URL_LENGTH - *index, "%%%02X", (unsigned char)c);
}