//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function prototypes
int is_valid_char(char c);
void sanitize_url(const char *input, char *output);
void display_result(const char *url, const char *sanitized_url);

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(input_url, sizeof(input_url), stdin) != NULL) {
        // Remove newline character from input
        input_url[strcspn(input_url, "\n")] = 0;

        // Sanitize the URL
        sanitize_url(input_url, sanitized_url);

        // Display the results
        display_result(input_url, sanitized_url);
    } else {
        printf("Error reading URL. Please try again.\n");
    }

    return 0;
}

int is_valid_char(char c) {
    // Define valid characters for URL
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~'
            || c == ':' || c == '/' || c == '?' || c == '&' || c == '='
            || c == '+' || c == '#' || c == '%');
}

void sanitize_url(const char *input, char *output) {
    int j = 0;
    
    // Process each character in the input URL
    for (int i = 0; input[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (is_valid_char(input[i])) {
            output[j++] = input[i];  // Append valid characters
        } else if (input[i] == ' ') {
            output[j++] = '%';        // Convert spaces to '%'
            output[j++] = '2';
            output[j++] = '0';
        }
    }

    output[j] = '\0'; // Null-terminate the output string
}

void display_result(const char *url, const char *sanitized_url) {
    printf("Original URL:     %s\n", url);
    printf("Sanitized URL:    %s\n", sanitized_url);
}