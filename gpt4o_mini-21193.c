//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH 2048

// Function to check if a character is valid for URL
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || 
            c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' || 
            c == ';' || c == ':' || c == '@' || c == '&' || c == '=' || 
            c == '+' || c == '$' || c == ',' || c == '?' || c == '/') ;
}

// Function to sanitize URL and return a sanitized version
void sanitize_url(const char *url, char *sanitized_url) {
    int j = 0; // Index for sanitized_url
    for (int i = 0; url[i] != '\0' && i < MAX_URL_LENGTH; i++) {
        if (is_valid_url_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            // Replace invalid character with '%'
            j += sprintf(sanitized_url + j, "%%%02X", (unsigned char)url[i]);
        }
    }
    sanitized_url[j] = '\0'; // Null terminate the sanitized URL string
}

// Function to display the results cheerily!
void display_sanitized_url(const char *original_url, const char *sanitized_url) {
    printf("Yippee! 🎉 The URL sanitization results are in!\n");
    printf("Original URL:  %s\n", original_url);
    printf("Sanitized URL: %s\n", sanitized_url);
    printf("Url is all cleaned up and ready to fly! ✈️\n");
}

int main() {
    // Cheerful greeting for the user!
    printf("🌟 Welcome to the Ultimate URL Sanitizer! 🌟\n");
    
    char original_url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    // Ask the user for a URL to sanitize
    printf("Please enter a URL to sanitize (up to %d characters):\n", MAX_URL_LENGTH);
    if (fgets(original_url, sizeof(original_url), stdin)) {
        // Remove trailing newline character
        original_url[strcspn(original_url, "\n")] = 0; 

        // Sanitize the URL
        sanitize_url(original_url, sanitized_url);

        // Display the cheerful results!
        display_sanitized_url(original_url, sanitized_url);
    } else {
        printf("Oops! It seems that we couldn't read your input. 😢\n");
    }

    // End of program cheer!
    printf("Thank you for using the Ultimate URL Sanitizer! 🌈 Have a fantastic day! 🌈\n");
    return 0;
}