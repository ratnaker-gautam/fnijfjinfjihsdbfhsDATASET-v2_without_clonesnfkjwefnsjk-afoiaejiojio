//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define OUTPUT_BUFFER_SIZE 4096

// Function prototypes
void sanitize_url(const char *url, char *sanitized_url);
int is_valid_character(char c);
void encode_special_characters(const char *url, char *encoded_url);
void print_url(const char *url);

int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[OUTPUT_BUFFER_SIZE];

    printf("Enter a URL to sanitize: ");
    fgets(url, MAX_URL_LENGTH, stdin);
    
    // Remove newline character if present
    url[strcspn(url, "\n")] = 0;

    sanitize_url(url, sanitized_url);
    print_url(sanitized_url);

    return 0;
}

// Function to sanitize the URL
void sanitize_url(const char *url, char *sanitized_url) {
    // Start encoding special characters
    encode_special_characters(url, sanitized_url);
}

// Function to check if the character is valid in a URL
int is_valid_character(char c) {
    return isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
           c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' ||
           c == ';' || c == ':' || c == '@' || c == '&' || c == '=' ||
           c == '+' || c == '$' || c == ',' || c == '/' || c == '?' ||
           c == '#' || c == '[' || c == ']';
}

// Function to encode special characters into percent-encoded format
void encode_special_characters(const char *url, char *encoded_url) {
    char *ptr = encoded_url;
    for(size_t i = 0; i < strlen(url); i++) {
        if (is_valid_character(url[i])) {
            *ptr++ = url[i];
        } else {
            // Convert non-valid character to percent-encoded form
            ptr += sprintf(ptr, "%%%02X", (unsigned char)url[i]);
        }
    }
    *ptr = '\0';  // Null-terminate the encoded URL
}

// Function to print the sanitized URL
void print_url(const char *url) {
    printf("Sanitized URL: %s\n", url);
}