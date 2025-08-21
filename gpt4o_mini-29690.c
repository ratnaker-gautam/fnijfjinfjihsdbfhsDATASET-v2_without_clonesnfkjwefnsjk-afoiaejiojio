//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char ch) {
    return isalnum(ch) || ch == '-' || ch == '_' || ch == '.' || ch == '~' || 
           ch == '!' || ch == '*' || ch == '\'' || ch == '(' || ch == ')' || 
           ch == ';' || ch == ':' || ch == '@' || ch == '&' || ch == '=' || 
           ch == '+' || ch == '$' || ch == ',' || ch == '/' || ch == '?' || 
           ch == '#' || ch == '[' || ch == ']' || ch == '%';
}

// Function to sanitize the URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; input_url[i] != '\0' && j < SANITIZED_URL_LENGTH - 1; i++) {
        if (is_valid_url_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        } else {
            // Replace invalid character with '%XX'
            j += sprintf(sanitized_url + j, "%%%02X", (unsigned char)input_url[i]);
        }
    }
    sanitized_url[j] = '\0'; // Null terminate the sanitized URL
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    printf("🌐 Welcome to the URL Sanitizer! 🌐\n");
    printf("Please enter a URL to sanitize: ");
    
    // Read user input URL
    if (fgets(input_url, MAX_URL_LENGTH, stdin)) {
        // Remove newline character if present
        input_url[strcspn(input_url, "\n")] = 0; 

        // Sanitize the URL
        sanitize_url(input_url, sanitized_url);

        // Output the sanitized URL
        printf("\n🔒 Your sanitized URL is: %s\n", sanitized_url);
    } else {
        printf("\n⚠️ Failed to read the URL. Please try again.\n");
    }

    printf("\n🛠️ Thank you for using the URL Sanitizer! Goodbye! 🛠️\n");
    
    return 0;
}