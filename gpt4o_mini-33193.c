//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define URL_MAX_LENGTH 2048
#define SANITIZED_URL_MAX_LENGTH (2 * URL_MAX_LENGTH)

// Function to check if a character is a valid URL character
int is_valid_url_char(char ch) {
    return (isalnum(ch) || ch == '-' || ch == '_' || ch == '.' || ch == '~' || 
            ch == '!' || ch == '*' || ch == '\'' || ch == '(' || ch == ')' ||
            ch == ';' || ch == ':' || ch == '@' || ch == '&' || ch == '=' ||
            ch == '+' || ch == '$' || ch == ',' || ch == '/' || ch == '?' ||
            ch == '#' || ch == '[' || ch == ']' || ch == '%');
}

// Function to sanitize a URL
void sanitize_url(const char *input, char *output) {
    size_t output_length = 0;

    for (size_t i = 0; input[i] != '\0' && output_length < SANITIZED_URL_MAX_LENGTH - 1; i++) {
        if (is_valid_url_char(input[i])) {
            output[output_length++] = input[i];
        } else {
            // Encode the special character in hexadecimal format
            output_length += sprintf(output + output_length, "%%%02X", (unsigned char)input[i]);
        }

        // To prevent buffer overflow, we limit the output length
        if (output_length >= SANITIZED_URL_MAX_LENGTH - 1) {
            break;
        }
    }

    output[output_length] = '\0';  // Null terminate the output string
}

// Function to get user input
void get_user_input(char *url) {
    printf("Please enter a URL (max %d characters): ", URL_MAX_LENGTH);
    if (fgets(url, URL_MAX_LENGTH, stdin) != NULL) {
        // Remove newline character from fgets
        url[strcspn(url, "\n")] = '\0';
    }
}

// Main function
int main() {
    char original_url[URL_MAX_LENGTH];
    char sanitized_url[SANITIZED_URL_MAX_LENGTH];

    // Step 1: Get input URL from user
    get_user_input(original_url);

    // Step 2: Sanitize the URL
    sanitize_url(original_url, sanitized_url);

    // Step 3: Output the sanitized URL
    printf("Original URL: %s\n", original_url);
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}