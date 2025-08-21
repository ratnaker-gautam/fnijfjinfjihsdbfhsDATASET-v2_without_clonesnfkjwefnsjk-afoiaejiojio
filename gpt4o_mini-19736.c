//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    // Would you look at that? Only a select few characters are valid!
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
            c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' ||
            c == ';' || c == ':' || c == '@' || c == '&' || c == '=' ||
            c == '+' || c == '$' || c == ',' || c == '/' || c == '?' || 
            c == '#' || c == '[' || c == ']' || c == '%');
}

// Function to sanitize the URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0; // Did you know? This keeps track of the truly valid characters we've found!
    
    // Should we traverse the input URL character by character? Absolutely!
    for (int i = 0; input_url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (is_valid_url_char(input_url[i])) {
            // A valid character! Let's add it!
            sanitized_url[j++] = input_url[i];
        } else {
            // Oh no! An invalid character? We must ignore it.
            // But wait! What about expressing this with a substitute?
            if (input_url[i] == ' ') {
                // A space! Let's replace it with a '+' for URL encoding!
                sanitized_url[j++] = '+';
            } else {
                // Encoded character representation? Fascinating! Let's do it!
                sprintf(&sanitized_url[j], "%%%02X", (unsigned char)input_url[i]);
                j += 3; // Because we have added three new characters!
            }
        }
    }
    sanitized_url[j] = '\0'; // Always good to null-terminate our strings, right?
}

// Main function to execute our program
int main() {
    // Let the user explore their input!
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize (max length %d): ", MAX_URL_LENGTH - 1);
    fgets(input_url, sizeof(input_url), stdin);
    
    // Remove potential newline character
    input_url[strcspn(input_url, "\n")] = '\0';

    // Shall we sanitize this URL? Yes, let's do it!
    sanitize_url(input_url, sanitized_url);

    // Time to reveal the sanitized URL! 
    printf("Sanitized URL: %s\n", sanitized_url);
    
    return 0; // A graceful exit, wouldn't you agree?
}