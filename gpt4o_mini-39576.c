//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_character(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == '/' || c == ':' || c == '?' || c == '&' || c == '=' || c == '#' || c == '@');
}

// URL Sanitization function
void sanitize_url(const char *input, char *output) {
    int output_index = 0;

    // Iterate through each character in the input URL
    for (int i = 0; i < strlen(input); i++) {
        char current_char = input[i];

        if (is_valid_url_character(current_char)) {
            output[output_index] = current_char;
            output_index++;
        }
        else {
            // Encode the character if it's not valid
            output_index += sprintf(output + output_index, "%%%02X", (unsigned char)current_char);
        }
    }
    output[output_index] = '\0';  // Null terminate the output string
}

// Helper function to read input from user
void get_user_input(char *buffer, int buffer_length) {
    printf("Enter a URL to sanitize (up to %d characters): ", buffer_length - 1);
    fgets(buffer, buffer_length, stdin);
    
    // Remove newline character
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

// Main function
int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    // Get user input
    get_user_input(input_url, sizeof(input_url));

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);

    // Output the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}