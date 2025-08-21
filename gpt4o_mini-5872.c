//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;="

bool is_safe_character(char c) {
    return strchr(ALLOWED_CHARACTERS, c) != NULL;
}

void sanitize_url(const char *input_url, char *output_url) {
    if (input_url == NULL || output_url == NULL) {
        fprintf(stderr, "Invalid input or output pointer.\n");
        exit(EXIT_FAILURE);
    }

    size_t output_index = 0;
    for (size_t i = 0; i < strlen(input_url) && output_index < MAX_URL_LENGTH - 1; i++) {
        char current_char = input_url[i];
        if (is_safe_character(current_char)) {
            output_url[output_index++] = current_char;
        } else {
            snprintf(output_url + output_index, MAX_URL_LENGTH - output_index, "%%%02X", (unsigned char)current_char);
            output_index += 3;  // Increment by the length of the encoded character
        }
    }
    output_url[output_index] = '\0';  // Null terminate the output URL

    if (output_index >= MAX_URL_LENGTH - 1) {
        fprintf(stderr, "Sanitized URL exceeds max length.\n");
        exit(EXIT_FAILURE);
    }
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize (max %d characters): ", MAX_URL_LENGTH - 1);
    
    if (fgets(input_url, sizeof(input_url), stdin) != NULL) {
        // Remove trailing newline character if present
        size_t length = strlen(input_url);
        if (length > 0 && input_url[length - 1] == '\n') {
            input_url[length - 1] = '\0';
        }

        // Perform sanitization
        sanitize_url(input_url, sanitized_url);

        printf("Original URL: %s\n", input_url);
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        fprintf(stderr, "Failed to read URL input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}