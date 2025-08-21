//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

/* A simple function to check for invalid characters */
int is_valid_character(char c) {
    return isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || 
           c == ':' || c == '/' || c == '?' || c == '#' || c == '[' || 
           c == ']' || c == '@' || c == '!' || c == '$' || c == '&' || 
           c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' || 
           c == ',' || c == ';' || c == '=';
}

/* Function to encode special characters */
void urlencode(const char *src, char *dest) {
    while (*src) {
        if (is_valid_character(*src))
            *dest++ = *src;
        else
            dest += sprintf(dest, "%%%02X", (unsigned char)*src);
        src++;
    }
    *dest = '\0'; // Null-terminate the destination string
}

/* Function to sanitize the URL */
char *sanitize_url(const char *url) {
    if (url == NULL) return NULL;

    char *sanitized = malloc(MAX_URL_LENGTH);
    if (!sanitized) {
        fprintf(stderr, "Failed to allocate memory for sanitized URL\n");
        return NULL;
    }

    // Start by copying the original URL
    strcpy(sanitized, url);

    // Check for malicious schemes
    if (strncmp(sanitized, "javascript:", 11) == 0 || 
        strncmp(sanitized, "data:", 5) == 0 || 
        strncmp(sanitized, "vbscript:", 9) == 0) {
        fprintf(stderr, "Malicious URL scheme detected!\n");
        free(sanitized);
        return NULL;
    }

    // Start sanitizing the URL
    char *result = malloc(MAX_URL_LENGTH);
    if (!result) {
        fprintf(stderr, "Failed to allocate memory for result URL\n");
        free(sanitized);
        return NULL;
    }

    urlencode(sanitized, result);
    free(sanitized); // Free intermediate sanitized copy
    return result;
}

int main() {
    char url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(url, sizeof(url), stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        return EXIT_FAILURE;
    }

    // Remove trailing newline character
    url[strcspn(url, "\n")] = 0;

    char *sanitized_url = sanitize_url(url);
  
    if (sanitized_url) {
        printf("Sanitized URL: %s\n", sanitized_url);
        free(sanitized_url);
    } else {
        printf("Failed to sanitize the URL.\n");
    }

    return EXIT_SUCCESS;
}