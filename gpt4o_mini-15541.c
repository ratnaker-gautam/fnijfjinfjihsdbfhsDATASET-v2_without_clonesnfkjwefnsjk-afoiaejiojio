//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;="

void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;
    
    for (int i = 0; input_url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (strchr(ALLOWED_CHARS, input_url[i]) != NULL) {
            sanitized_url[j++] = input_url[i];
        } else {
            snprintf(sanitized_url + j, MAX_URL_LENGTH - j, "%%%02X", (unsigned char)input_url[i]);
            j += 3;
        }
    }
    sanitized_url[j] = '\0';
}

void print_statistics(const char *original_url, const char *sanitized_url) {
    int original_length = strlen(original_url);
    int sanitized_length = strlen(sanitized_url);
    printf("Original URL Length: %d\n", original_length);
    printf("Sanitized URL Length: %d\n", sanitized_length);
    
    if (original_length == sanitized_length) {
        printf("No characters were replaced in the URL.\n");
    } else {
        printf("Number of characters replaced: %d\n", sanitized_length - original_length);
        printf("Sanitization Ratio: %.2f\n", (float)(original_length - sanitized_length) / original_length);
    }
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(input_url, sizeof(input_url), stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        return EXIT_FAILURE;
    }
    
    // Remove trailing newline character from fgets
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }

    sanitize_url(input_url, sanitized_url);
    printf("Sanitized URL: %s\n", sanitized_url);
    
    print_statistics(input_url, sanitized_url);
    
    return EXIT_SUCCESS;
}