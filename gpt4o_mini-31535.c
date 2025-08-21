//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function prototypes
void sanitize_url(const char *input_url, char *output_url);
int is_valid_url_character(char c);
void replace_spaces(char *url, char replacement);

// Main function
int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    fgets(input_url, sizeof(input_url), stdin);
    
    // Remove newline character if it's present
    input_url[strcspn(input_url, "\n")] = 0;

    sanitize_url(input_url, sanitized_url);
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}

// Function to sanitize URL
void sanitize_url(const char *input_url, char *output_url) {
    int j = 0;

    // Iterate through each character in the input URL
    for (int i = 0; input_url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        char current_char = input_url[i];

        // Check if the character is a valid URL character
        if (is_valid_url_character(current_char)) {
            output_url[j++] = current_char;
        }
    }

    // Null terminate the sanitized string
    output_url[j] = '\0';

    // Replace spaces with %20
    replace_spaces(output_url, '%');
}

// Function to check if a character is valid in a URL
int is_valid_url_character(char c) {
    return isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~'
           || c == ':' || c == '/' || c == '?' || c == '#' 
           || c == '[' || c == ']' || c == '@' 
           || c == '!' || c == '$' || c == '&' 
           || c == '\'' || c == '(' || c == ')' 
           || c == '*' || c == '+' || c == ',' 
           || c == ';' || c == '=' || c == '%';
}

// Function to replace spaces in a URL with '%20'
void replace_spaces(char *url, char replacement) {
    char temp[MAX_URL_LENGTH];
    int j = 0;

    for (int i = 0; url[i] != '\0'; i++) {
        if (url[i] == ' ') {
            // Adding '%20' for every space found
            if (j + 2 < MAX_URL_LENGTH - 1) { // ensuring we don't overflow
                temp[j++] = replacement; // '%'
                temp[j++] = '2';
                temp[j++] = '0';
            }
        } else {
            temp[j++] = url[i];
        }
    }
    temp[j] = '\0';

    // Copy the modified URL back to the original
    strncpy(url, temp, MAX_URL_LENGTH);
}