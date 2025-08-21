//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SAFE_CHARACTERS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; input_url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (strchr(SAFE_CHARACTERS, input_url[i]) != NULL) {
            sanitized_url[j++] = input_url[i];
        } else {
            j += snprintf(sanitized_url + j, MAX_URL_LENGTH - j, "%%%02X", (unsigned char)input_url[i]);
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

void print_url(const char *url) {
    printf("Sanitized URL: %s\n", url);
}

int validate_url(const char *url) {
    // Simple validation check (to be expanded for production use)
    if (strstr(url, "://") != NULL) {
        return 1; // URL is valid
    } else {
        return 0; // URL is invalid
    }
}

void get_input_url(char *input_url) {
    printf("Enter a URL to sanitize: ");
    if (fgets(input_url, MAX_URL_LENGTH, stdin) != NULL) {
        size_t len = strlen(input_url);
        if (len > 0 && input_url[len - 1] == '\n') {
            input_url[len - 1] = '\0'; // Remove newline character
        }
    } else {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
}

void display_result(const char *input_url, const char *sanitized_url) {
    printf("Original URL: %s\n", input_url);
    print_url(sanitized_url);
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    get_input_url(input_url);
    
    if (validate_url(input_url)) {
        sanitize_url(input_url, sanitized_url);
        display_result(input_url, sanitized_url);
    } else {
        printf("Invalid URL format. Make sure it contains '://'.\n");
    }

    return 0;
}