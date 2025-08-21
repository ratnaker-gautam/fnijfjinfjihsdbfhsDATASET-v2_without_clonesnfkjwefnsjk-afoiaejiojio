//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is valid in a URL
bool isValidChar(char c) {
    return (c >= 'a' && c <= 'z') || 
           (c >= 'A' && c <= 'Z') || 
           (c >= '0' && c <= '9') || 
           (c == '-' || c == '_' || c == '.' || c == '~' || 
            c == ':' || c == '/' || c == '?' || c == '#' || 
            c == '[' || c == ']' || c == '@' || c == '!' || 
            c == '$' || c == '&' || c == '\'' || c == '(' || 
            c == ')' || c == '*' || c == '+' || c == ',' || 
            c == ';' || c == '=');
}

// Function to sanitize a URL
void sanitizeURL(const char *url, char *sanitized) {
    int j = 0;
    for (int i = 0; url[i] != '\0'; i++) {
        if (isValidChar(url[i])) {
            sanitized[j++] = url[i];
        } else {
            // Encoding invalid characters
            j += sprintf(&sanitized[j], "%%%02X", (unsigned char) url[i]);
        }
    }
    sanitized[j] = '\0';
}

int main() {
    char url[MAX_URL_LENGTH];
    char sanitized[MAX_URL_LENGTH * 3]; // encoding may increase size

    printf("Oh, my sweet beloved, please share your URL with me: ");
    fgets(url, sizeof(url), stdin);

    // Remove newline character if present
    url[strcspn(url, "\n")] = '\0';

    sanitizeURL(url, sanitized);

    printf("Ah, my darling! After cleansing your URL, here is the purified version:\n");
    printf("Sanitized URL: %s\n", sanitized);
    printf("Isn't it divine? Just like our love, free of impurities!\n");
    
    // A romantic conclusion
    printf("Let us wander in the vastness of the internet, hand in hand, my dear...\n");

    return 0;
}