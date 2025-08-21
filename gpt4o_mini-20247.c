//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define maximum length for URLs
#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
            c == ':' || c == '/' || c == '?' || c == '#' ||
            c == '[' || c == ']' || c == '@' || c == '!' ||
            c == '$' || c == '&' || c == '\'' || c == '(' ||
            c == ')' || c == '*' || c == '+' || c == ',' ||
            c == ';' || c == '=');
}

// Function to sanitize a URL by removing invalid characters
void sanitize_url(const char* input_url, char* sanitized_url) {
    int j = 0; // Iterator for sanitized URL
    for (int i = 0; i < strlen(input_url); i++) {
        if (is_valid_url_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        } else {
            // If character is not valid, convert to "%XX" format
            j += sprintf(sanitized_url + j, "%%%02X", (unsigned char)input_url[i]);
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the string
}

// Function to get a URL from user input
void get_url_from_user(char* url) {
    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);
    url[strcspn(url, "\n")] = '\0'; // Remove newline character
}

// Function to perform URL parsing and display
void display_sanitized_url(const char* sanitized_url) {
    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Allocating extra space

    // Get URL input from user
    get_url_from_user(input_url);

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);

    // Display the sanitized URL
    display_sanitized_url(sanitized_url);

    return 0;
}