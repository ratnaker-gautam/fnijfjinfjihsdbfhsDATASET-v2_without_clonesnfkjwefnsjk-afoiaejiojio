//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH (MAX_URL_LENGTH * 3) // Consider percent encoding

void display_banner() {
    printf("Welcome to the URL Sanitizer 3000!\n");
    printf("-----------------------------------\n");
    printf("This program will cleanse your URLs\n");
    printf("from forbidden characters, ensuring a safe journey.\n\n");
}

void url_encode(const char *url, char *sanitized_url) {
    char *ptr = sanitized_url;
    
    for (int i = 0; url[i] != '\0'; i++) {
        if (isalnum(url[i]) || url[i] == '-' || url[i] == '_' || url[i] == '.' || url[i] == '~') {
            *ptr++ = url[i]; // Safe characters, copy as is
        } else {
            // Encode unsafe characters
            ptr += sprintf(ptr, "%%%02X", (unsigned char)url[i]);
        }
    }
    *ptr = '\0'; // Null terminator for the sanitized URL
}

int main() {
    char original_url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    display_banner();

    printf("Enter your URL to be sanitized: ");
    if (fgets(original_url, sizeof(original_url), stdin) == NULL) {
        fprintf(stderr, "Error reading the URL.\n");
        return 1;
    }

    // Remove newline character if present
    size_t len = strlen(original_url);
    if (len > 0 && original_url[len - 1] == '\n') {
        original_url[len - 1] = '\0';
    }

    // Perform URL encoding
    url_encode(original_url, sanitized_url);

    // Display the results
    printf("Original URL:\n%s\n", original_url);
    printf("Sanitized URL:\n%s\n", sanitized_url);
    printf("Thank you for using URL Sanitizer 3000! Safe travels across the web!\n");

    return 0;
}