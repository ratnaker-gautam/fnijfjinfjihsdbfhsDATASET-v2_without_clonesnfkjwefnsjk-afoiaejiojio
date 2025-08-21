//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define URL_MAX_LENGTH 2048

// Function prototypes
char *sanitize_url(const char *url);
int is_safe_char(char c);
void append_safe_char(char *dest, char c, int *index);

int main() {
    char url[URL_MAX_LENGTH];
    printf("Enter the URL to sanitize: ");
    fgets(url, URL_MAX_LENGTH, stdin);

    // Remove the newline character
    size_t len = strlen(url);
    if (len > 0 && url[len - 1] == '\n') {
        url[len - 1] = '\0';
    }

    char *sanitized_url = sanitize_url(url);
    if (sanitized_url) {
        printf("Sanitized URL: %s\n", sanitized_url);
        free(sanitized_url);
    } else {
        printf("Error sanitizing URL.\n");
    }

    return 0;
}

// Function to sanitize the URL
char *sanitize_url(const char *url) {
    char *sanitized = malloc(URL_MAX_LENGTH);
    if (!sanitized) {
        fprintf(stderr, "Memory allocation failed.\n");
        return NULL;
    }

    int index = 0;
    for (size_t i = 0; i < strlen(url); ++i) {
        char current_char = url[i];

        // Append safe characters
        if (is_safe_char(current_char)) {
            append_safe_char(sanitized, current_char, &index);
        }
        // Convert unsafe characters to hexadecimal escape sequence
        else {
            sprintf(sanitized + index, "%%%02X", (unsigned char)current_char);
            index += 3; // Increment index by 3 for the escape sequence
        }
    }

    sanitized[index] = '\0'; // Null-terminate the sanitized string
    return sanitized;
}

// Function to check if a character is safe
int is_safe_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~');
}

// Function to append a safe character to the destination string
void append_safe_char(char *dest, char c, int *index) {
    dest[*index] = c;
    (*index)++;
}