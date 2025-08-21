//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SAFE_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;=%"

int is_safe_char(char c) {
    return strchr(SAFE_CHARS, c) != NULL;
}

void sanitize_url_recursive(const char *input, char *output, int *index) {
    if (*input == '\0') {
        output[*index] = '\0';  // Null terminate the output string
        return;
    }

    // Check if the current character is safe
    if (is_safe_char(*input)) {
        output[*index] = *input;  // Add it to the output
        (*index)++;
    } else {
        output[*index] = '%';  // Start encoding unsafe character as hex
        snprintf(output + *index + 1, 3, "%02X", (unsigned char)*input);  // Convert to hex
        *index += 3;  // Move index past the hex representation
    }

    // Recursive call with the next character
    sanitize_url_recursive(input + 1, output, index);
}

void sanitize_url(const char *input, char *output) {
    int index = 0;
    sanitize_url_recursive(input, output, &index);
}

int main() {
    char input[MAX_URL_LENGTH];
    char output[MAX_URL_LENGTH * 3];  // Each character can take up to 3 bytes (one for '%' and two for hex)

    printf("Enter the URL to sanitize: ");
    fgets(input, sizeof(input), stdin);
  
    // Remove newline character from input
    input[strcspn(input, "\n")] = 0;

    sanitize_url(input, output);

    printf("Sanitized URL: %s\n", output);
    return 0;
}