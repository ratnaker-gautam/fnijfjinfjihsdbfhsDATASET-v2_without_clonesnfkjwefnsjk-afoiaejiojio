//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

void to_lowercase(char *string) {
    for (int i = 0; string[i]; i++) {
        string[i] = tolower(string[i]);
    }
}

int is_safe_char(char c) {
    // Check for alphanumeric characters and a few safe symbols
    return (isalnum(c) || c == '-' || c == '.' || c == '_' || c == '~' || 
            c == '?' || c == '&' || c == '=' || c == ':' || c == '/' || 
            c == '%');
}

void sanitize_url(const char *url, char *sanitized_url) {
    int j = 0; // Index for the sanitized URL
    for (int i = 0; url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (is_safe_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            // If the character is not safe, percent-encode it
            j += sprintf(sanitized_url + j, "%%%02X", (unsigned char)url[i]);
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize (max %d characters):\n", MAX_URL_LENGTH - 1);
    fgets(url, sizeof(url), stdin);
    
    // Remove new line character if it exists
    url[strcspn(url, "\n")] = 0;

    // Convert the URL to lowercase for uniformity
    to_lowercase(url);

    sanitize_url(url, sanitized_url);

    printf("Sanitized URL:\n%s\n", sanitized_url);
    return 0;
}