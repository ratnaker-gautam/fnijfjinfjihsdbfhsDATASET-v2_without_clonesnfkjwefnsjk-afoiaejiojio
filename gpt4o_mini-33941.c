//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define URL_SIZE 2048
#define SANITIZED_URL_SIZE 2048

bool is_valid_character(char ch) {
    // Allow alphanumeric characters and a few special characters
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9') || (ch == '-') || (ch == '.') ||
           (ch == '/') || (ch == ':') || (ch == '?') ||
           (ch == '&') || (ch == '=') || (ch == '%');
}

void url_sanitizer(const char *url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; url[i] != '\0' && j < SANITIZED_URL_SIZE - 1; i++) {
        char ch = url[i];
        if (is_valid_character(ch)) {
            sanitized_url[j++] = ch;
        } else {
            // Handle the sanitization for invalid characters
            snprintf(&sanitized_url[j], 4, "%%%02X", (unsigned char)ch);
            j += 3;  // Increase by 3 for the added %XX
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

int main() {
    char input_url[URL_SIZE];
    char sanitized_url[SANITIZED_URL_SIZE];

    printf("Enter a URL to sanitize: ");
    if (fgets(input_url, sizeof(input_url), stdin) == NULL) {
        perror("Error reading URL");
        return EXIT_FAILURE;
    }

    // Remove the newline character at the end, if any
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }

    url_sanitizer(input_url, sanitized_url);

    printf("Original URL: %s\n", input_url);
    printf("Sanitized URL: %s\n", sanitized_url);

    return EXIT_SUCCESS;
}