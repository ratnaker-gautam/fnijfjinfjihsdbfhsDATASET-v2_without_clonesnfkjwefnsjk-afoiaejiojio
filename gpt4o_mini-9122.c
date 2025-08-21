//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define MAX_SANITIZED_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    return isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
           c == ':' || c == '/' || c == '?' || c == '#' || c == '[' || 
           c == ']' || c == '@' || c == '!' || c == '$' || c == '&' || 
           c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' || 
           c == ',' || c == ';' || c == '=' || c == '%';
}

// Function to sanitize the URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; input_url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (is_valid_url_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        } else {
            // Convert invalid characters to '%XX' format
            int len = snprintf(&sanitized_url[j], MAX_URL_LENGTH - j, "%%%02X", (unsigned char) input_url[i]);
            j += len;
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

// Function to get user input
void get_user_input(char *url) {
    printf("Enter a URL to sanitize (max length %d): ", MAX_URL_LENGTH);
    fgets(url, MAX_URL_LENGTH, stdin);
    
    // Remove the newline character if present
    size_t len = strlen(url);
    if (len > 0 && url[len - 1] == '\n') {
        url[len - 1] = '\0';
    }
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_SANITIZED_URL_LENGTH];
    char choice[3];

    printf("Welcome to the URL Sanitizer!\n");

    do {
        get_user_input(input_url);

        sanitize_url(input_url, sanitized_url);
        
        printf("Sanitized URL: %s\n", sanitized_url);

        printf("Do you want to sanitize another URL? (yes/no): ");
        fgets(choice, sizeof(choice), stdin);
        // Normalize input to lower case
        for (int i = 0; choice[i]; i++) {
            choice[i] = tolower(choice[i]);
        }
        
    } while (strncmp(choice, "yes", 3) == 0);

    printf("Thank you for using the URL Sanitizer!\n");
    
    return 0;
}