//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;="

bool is_allowed_character(char ch) {
    return strchr(ALLOWED_CHARACTERS, ch) != NULL;
}

void sanitize_url(const char* input_url, char* sanitized_url) {
    size_t len = strlen(input_url);
    size_t j = 0;

    for (size_t i = 0; i < len; i++) {
        char ch = input_url[i];

        if (is_allowed_character(ch)) {
            sanitized_url[j++] = ch;
        } else {
            // If the character is not allowed, encode it as a percent-encoded value
            j += sprintf(sanitized_url + j, "%%%02X", (unsigned char)ch);
        }
    }

    sanitized_url[j] = '\0'; // Null-terminate the sanitized string
}

void read_and_sanitize_url() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Overestimate size to accommodate percent encoding

    printf("Enter a URL to sanitize: ");
    if (fgets(input_url, sizeof(input_url), stdin) != NULL) {
        // Remove the newline character if present
        input_url[strcspn(input_url, "\n")] = 0;

        sanitize_url(input_url, sanitized_url);
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        printf("Error reading URL. Please try again.\n");
    }
}

int main() {
    printf("URL Sanitizer - a simple C program\n");
    printf("This program will sanitize a given URL.\n");
    
    while (true) {
        read_and_sanitize_url();

        printf("Would you like to sanitize another URL? (y/n): ");
        char choice = getchar();
        getchar(); // consume the newline character
        if (choice != 'y' && choice != 'Y') {
            break;
        }
    }

    printf("Thank you for using the URL Sanitizer. Goodbye!\n");
    return 0;
}