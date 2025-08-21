//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_URL_LEN 2048
#define SANITIZED_URL_LEN 4096

void print_instructions() {
    printf("*********************************\n");
    printf("*      C URL Sanitizer Tool     *\n");
    printf("*********************************\n");
    printf("Please enter a URL to sanitize:\n");
}

char *sanitize_url(const char *url) {
    char *sanitized = (char *)malloc(SANITIZED_URL_LEN);
    if (!sanitized) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    int j = 0;

    const char *unsafe_chars = " \"<>#{}|\\^[]`";
    
    for (int i = 0; url[i] != '\0' && i < MAX_URL_LEN; i++) {
        if (strchr(unsafe_chars, url[i]) != NULL) {
            // Convert unsafe characters to hex equivalents
            j += sprintf(&sanitized[j], "%%%02X", (unsigned char)url[i]);
        } else {
            sanitized[j++] = url[i];
        }
    }

    sanitized[j] = '\0';
    return sanitized;
}

int main() {
    char input_url[MAX_URL_LEN];

    print_instructions();

    // Read input URL
    if (fgets(input_url, MAX_URL_LEN, stdin) == NULL) {
        fprintf(stderr, "Error reading URL\n");
        return EXIT_FAILURE;
    }

    // Remove newline character read by fgets if present
    input_url[strcspn(input_url, "\n")] = '\0';

    // Check if URL is too long
    if (strlen(input_url) >= MAX_URL_LEN) {
        fprintf(stderr, "Error: URL exceeds the maximum length of %d characters.\n", MAX_URL_LEN);
        return EXIT_FAILURE;
    }

    // Sanitize URL
    char *sanitized_url = sanitize_url(input_url);

    // Display results
    printf("Original URL: %s\n", input_url);
    printf("Sanitized URL: %s\n", sanitized_url);

    // Free allocated memory
    free(sanitized_url);

    return EXIT_SUCCESS;
}