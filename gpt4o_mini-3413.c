//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SAFE_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;="

void convert_to_hex(char ch, char *output) {
    sprintf(output, "%%%02X", (unsigned char)ch);
}

int is_safe_char(char ch) {
    return strchr(SAFE_CHARACTERS, ch) != NULL || isalnum(ch);
}

void sanitize_url(const char *input_url, char *sanitized_url) {
    int length = strlen(input_url);
    char hex_buffer[4]; // To hold the hex representation of special characters
    int j = 0; // Index for sanitized_url

    for (int i = 0; i < length; i++) {
        if (is_safe_char(input_url[i])) {
            sanitized_url[j++] = input_url[i]; // Add safe character directly
        } else { // Convert unsafe character to hex format
            convert_to_hex(input_url[i], hex_buffer);
            sanitized_url[j++] = hex_buffer[0]; // First part of hex string
            sanitized_url[j++] = hex_buffer[1]; // Second part of hex string
            sanitized_url[j++] = hex_buffer[2]; // Third part of hex string
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Each character can take up to 3 in sanitized form

    printf("Welcome to the URL Sanitizer!\n");
    printf("Please enter the URL you wish to sanitize:\n");
    fgets(input_url, sizeof(input_url), stdin);

    // Remove newline character if present
    input_url[strcspn(input_url, "\n")] = '\0';

    printf("Sanitizing the URL... \n");
    sanitize_url(input_url, sanitized_url);
    
    printf("Original URL: %s\n", input_url);
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}