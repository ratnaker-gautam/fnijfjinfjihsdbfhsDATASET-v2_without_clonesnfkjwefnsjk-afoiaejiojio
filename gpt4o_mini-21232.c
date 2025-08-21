//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to determine if the character is allowed in a URL
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
            c == ':' || c == '/' || c == '?' || c == '#' || c == '[' || 
            c == ']' || c == '@' || c == '!' || c == '$' || c == '&' || 
            c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' || 
            c == ',' || c == ';' || c == '=');
}

// Function to sanitize the input URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; input_url[i] != '\0' && i < MAX_URL_LENGTH; ++i) {
        if (is_valid_url_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        } else {
            // If invalid character found, replace it with '%'
            sanitized_url[j++] = '%';
            snprintf(sanitized_url + j, 3, "%02X", (unsigned char)input_url[i]);
            j += 2;
        }
    }
    sanitized_url[j] = '\0';  // Null-terminate the sanitized string
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Allocating more space for potential encoding

    printf("🌟 Welcome to the Happy URL Sanitizer! 🌟\n");

    // Prompt user for a URL
    printf("Please enter a URL to sanitize:\n");
    fgets(input_url, MAX_URL_LENGTH, stdin);
    
    // Remove trailing newline character if present
    input_url[strcspn(input_url, "\n")] = 0;

    // Sanitize the input URL
    sanitize_url(input_url, sanitized_url);

    // Display the result
    printf("🌈 Original URL: %s\n", input_url);
    printf("✨ Sanitized URL: %s\n", sanitized_url);
    
    // Happy message
    printf("🎉 Thanks for using the Happy URL Sanitizer! Remember to keep your URLs clean! 🎉\n");

    return 0;
}