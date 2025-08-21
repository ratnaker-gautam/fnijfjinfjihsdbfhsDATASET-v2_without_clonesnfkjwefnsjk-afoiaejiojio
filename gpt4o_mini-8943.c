//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || 
            c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' || 
            c == ';' || c == ':' || c == '@' || c == '&' || c == '=' || 
            c == '+' || c == '$' || c == ',' || c == '/' || c == '?' || 
            c == '#' || c == '[' || c == ']');
}

// Function to sanitize URL
void sanitize_url(const char *url, char *sanitized_url) {
    int j = 0;

    for (int i = 0; url[i] != '\0' && j < SANITIZED_URL_LENGTH - 1; i++) {
        char c = url[i];

        if (is_valid_url_char(c)) {
            sanitized_url[j++] = c;
        } else {
            // Convert non-valid characters to percent-encoded format
            sprintf(&sanitized_url[j], "%%%02X", (unsigned char)c);
            j += 3; // Move past the three characters we just added
        }
    }

    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

// Function to get input from the user
void get_user_input(char *input_buffer, int buffer_size) {
    printf("Enter a URL to sanitize (max %d characters): ", buffer_size - 1);
    fgets(input_buffer, buffer_size, stdin);

    // Remove the newline character, if present
    size_t length = strlen(input_buffer);
    if (length > 0 && input_buffer[length - 1] == '\n') {
        input_buffer[length - 1] = '\0';
    }
}

int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    printf("Welcome to the URL Sanitizer!\n");
    printf("This awesome tool will clean any URL you throw at it!\n");

    // Get URL from the user
    get_user_input(url, MAX_URL_LENGTH);

    // Sanitize the URL
    sanitize_url(url, sanitized_url);

    // Display the results
    printf("Original URL: %s\n", url);
    printf("Sanitized URL: %s\n", sanitized_url);

    printf("Thanks for using the URL Sanitizer! Have a great day!\n");
    return 0;
}