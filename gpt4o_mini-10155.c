//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH MAX_URL_LENGTH + 1

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    // Allowed characters: a-z, A-Z, 0-9, -._~:/?#[\]@!$&'()*+,;=
    return (isalnum(c) || c == '-' || c == '.' || c == '_' || c == '~' || 
            c == ':' || c == '/' || c == '?' || c == '#' || c == '[' || 
            c == ']' || c == '@' || c == '!' || c == '$' || c == '&' || 
            c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' || 
            c == ',' || c == ';' || c == '=');
}

// Function to sanitize URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; i < strlen(input_url); i++) {
        if (is_valid_url_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        } else {
            // Replace invalid character with a safe placeholder (e.g., "_")
            sanitized_url[j++] = '_';
        }
    }
    sanitized_url[j] = '\0';  // Null-terminate the string
}

// Function to print welcome message
void print_welcome() {
    printf("=======================================\n");
    printf("           URL Sanitizer              \n");
    printf("  Let's clean up those URLs together! \n");
    printf("=======================================\n");
}

// Function to get user input
void get_user_input(char *url_input) {
    printf("Enter a URL (max %d characters): ", MAX_URL_LENGTH);
    fgets(url_input, MAX_URL_LENGTH, stdin);
    url_input[strcspn(url_input, "\n")] = 0;  // Remove newline character
}

// Main function
int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];
    
    // Print welcome message
    print_welcome();
    
    // Get user input
    get_user_input(input_url);
    
    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);
    
    // Print the sanitized URL
    printf("\nOriginal URL:\n%s\n", input_url);
    printf("Sanitized URL:\n%s\n", sanitized_url);
    
    // Farewell message
    printf("=======================================\n");
    printf("      Thank you for using this tool!  \n");
    printf("=======================================\n");
    
    return 0;
}