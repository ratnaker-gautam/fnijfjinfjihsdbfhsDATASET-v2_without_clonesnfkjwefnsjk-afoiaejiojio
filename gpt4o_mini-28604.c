//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define WHITELIST_SIZE 12

// Function to validate characters in a URL
int is_safe_char(char ch) {
    char safe_chars[] = "abcdefghijklmnopqrstuvwxyz"
                        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                        "0123456789"
                        "-._~:/?#[]@!$&'()*+,;=";
    return (strchr(safe_chars, ch) != NULL);
}

// Function to sanitize the input URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    size_t len = strlen(input_url);
    size_t sanitized_index = 0;

    for (size_t i = 0; i < len && sanitized_index < MAX_URL_LENGTH - 1; i++) {
        char ch = input_url[i];
        if (is_safe_char(ch)) {
            sanitized_url[sanitized_index++] = ch;
        } else {
            // Encode unsafe characters as %XX
            sanitized_index += snprintf(sanitized_url + sanitized_index, 
                                         MAX_URL_LENGTH - sanitized_index, 
                                         "%%%02X", (unsigned char)ch);
        }
    }
    sanitized_url[sanitized_index] = '\0';
}

// Function to check if the URL starts with http or https
int is_valid_url(const char *url) {
    return (strncmp(url, "http://", 7) == 0 || strncmp(url, "https://", 8) == 0);
}

// Function to get user input securely
void get_user_input(char *input_buffer, size_t buffer_size) {
    if (fgets(input_buffer, buffer_size, stdin) != NULL) {
        // Remove the newline character if present
        size_t len = strlen(input_buffer);
        if (len > 0 && input_buffer[len - 1] == '\n') {
            input_buffer[len - 1] = '\0';
        }
    }
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize (max length %d):\n", MAX_URL_LENGTH);
    get_user_input(input_url, sizeof(input_url));

    if (!is_valid_url(input_url)) {
        fprintf(stderr, "Invalid URL. Please ensure it starts with http:// or https://\n");
        return EXIT_FAILURE;
    }

    sanitize_url(input_url, sanitized_url);

    printf("Sanitized URL: %s\n", sanitized_url);

    return EXIT_SUCCESS;
}