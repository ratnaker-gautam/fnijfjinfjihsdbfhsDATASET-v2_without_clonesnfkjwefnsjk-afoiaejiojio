//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH 4096

// Function to sanitize a given URL
void sanitize_url(const char *url, char *sanitized_url) {
    // Initialize the sanitized URL
    int j = 0;

    for (int i = 0; url[i] != '\0' && i < MAX_URL_LENGTH; i++) {
        // Allow alphanumeric characters and some safe symbols
        if (isalnum(url[i]) || url[i] == '-' || url[i] == '_' || url[i] == '.' || url[i] == '~') {
            sanitized_url[j++] = url[i];
        } 
        // Percent-encoding for unsafe characters
        else {
            j += snprintf(sanitized_url + j, SANITIZED_URL_LENGTH - j, "%%%02X", (unsigned char)url[i]);
        }
    }
    sanitized_url[j] = '\0';  // Null-terminate the sanitized URL
}

// Function to display the result
void display_result(const char *original, const char *sanitized) {
    printf("Original URL: %s\n", original);
    printf("Sanitized URL: %s\n", sanitized);
}

// Main function
int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    // Exciting welcome message
    printf("Welcome to the Ultimate URL Sanitizer!\n");
    printf("Let's make your URLs safe and sound, shall we?\n");
    
    // Prompt user for URL input
    printf("Enter a URL to sanitize (max %d characters): ", MAX_URL_LENGTH);
    fgets(url, sizeof(url), stdin);
    
    // Remove trailing newline character from fgets
    size_t len = strlen(url);
    if (len > 0 && url[len - 1] == '\n') {
        url[len - 1] = '\0';
    }

    // Sanitize the URL
    sanitize_url(url, sanitized_url);

    // Display the result
    display_result(url, sanitized_url);
    
    printf("URL sanitization completed! Stay safe on the web!\n");
    return 0;
}