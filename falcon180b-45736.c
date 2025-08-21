//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;=%"

// Function to check if a character is allowed in a URL
int is_allowed_character(char c) {
    char *allowed_characters = ALLOWED_CHARACTERS;
    while (*allowed_characters) {
        if (*allowed_characters == c) {
            return 1;
        }
        allowed_characters++;
    }
    return 0;
}

// Function to sanitize a URL by removing any disallowed characters
void sanitize_url(char *url) {
    int i = 0;
    int j = 0;
    while (url[i]) {
        if (is_allowed_character(url[i])) {
            url[j++] = url[i];
        }
        i++;
    }
    url[j] = '\0';
}

int main() {
    char input_url[MAX_URL_LENGTH];

    // Get user input
    printf("Enter a URL to sanitize: ");
    fgets(input_url, MAX_URL_LENGTH, stdin);

    // Remove newline character from input
    input_url[strcspn(input_url, "\n")] = '\0';

    // Sanitize URL
    sanitize_url(input_url);

    // Print sanitized URL
    printf("Sanitized URL: %s\n", input_url);

    return 0;
}