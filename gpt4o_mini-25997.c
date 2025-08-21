//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 2048

// Function to check if the character is valid for a URL
int is_valid_url_char(char c) {
    return (c >= 'a' && c <= 'z') || 
           (c >= 'A' && c <= 'Z') || 
           (c >= '0' && c <= '9') || 
           (c == '-') || (c == '_') || 
           (c == '.') || (c == '~') || 
           (c == '/') || (c == ':') || 
           (c == '?') || (c == '=') || 
           (c == '&') || (c == '%'); 
}

// Function to sanitize a URL
void sanitize_url(const char* input, char* output) {
    int output_index = 0;
    // Loop through each character in the input string
    for (int i = 0; input[i] != '\0' && output_index < MAX_URL_LENGTH - 1; i++) {
        char current_char = input[i];

        // Check if the character is valid
        if (is_valid_url_char(current_char)) {
            output[output_index++] = current_char; // Append valid character to output
        } else {
            // Encode invalid characters as percent-encoded
            snprintf(output + output_index, MAX_URL_LENGTH - output_index, "%%%02X", (unsigned char)current_char);
            output_index += 3; // Each encoded character takes 3 places
        }
    }
    output[output_index] = '\0'; // Null terminate the output string
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Welcome to the Happy URL Sanitizer!\n");
    printf("Please enter a URL to sanitize (max %d characters):\n", MAX_URL_LENGTH - 1);
    fgets(input_url, sizeof(input_url), stdin);

    // Remove newline character from the input if present
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }

    // Sanitize the input URL
    sanitize_url(input_url, sanitized_url);

    // Output the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);
    
    printf("Thank you for using the Happy URL Sanitizer! Keep smiling!\n");

    return 0;
}