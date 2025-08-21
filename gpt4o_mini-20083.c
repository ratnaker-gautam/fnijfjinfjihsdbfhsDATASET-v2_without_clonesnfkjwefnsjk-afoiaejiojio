//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 2048
#define MAX_OUTPUT_LENGTH 2048

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_valid_character(char c) {
    // Allow alphanumeric characters, '-', '_', '~', and '.'.
    return (isalnum(c) || c == '-' || c == '_' || c == '~' || c == '.');
}

void sanitize_url(const char *input, char *output) {
    int j = 0;
    // Quality check for length
    if (strlen(input) >= MAX_INPUT_LENGTH) {
        fprintf(stderr, "Input URL is too long.\n");
        exit(EXIT_FAILURE);
    }

    // Cleanse the input URL
    for (int i = 0; input[i] != '\0'; i++) {
        // Convert to lowercase
        char current = input[i];
        if (is_valid_character(current)) {
            output[j++] = current;
        } else {
            // Encoding special characters
            j += sprintf(&output[j], "%%%02X", (unsigned char)current);
        }
    }
    output[j] = '\0'; // Null-terminate the sanitized URL
}

void print_investigation(const char *url) {
    printf("Ah, my dear Watson, an intriguing URL has surfaced: %s\n", url);
    
    char sanitized[MAX_OUTPUT_LENGTH];
    
    // Proceed to sanitize this nefarious URL
    sanitize_url(url, sanitized);
    
    printf("Upon careful scrutiny, the sanitized URL is: %s\n", sanitized);
}

int main() {
    char url_input[MAX_INPUT_LENGTH];

    printf("Elementary! Enter the URL that requires sanitization: ");
    fgets(url_input, sizeof(url_input), stdin);
    
    // Remove the newline character from the input
    url_input[strcspn(url_input, "\n")] = 0;

    // Engaging in an investigation
    print_investigation(url_input);

    return 0;
}