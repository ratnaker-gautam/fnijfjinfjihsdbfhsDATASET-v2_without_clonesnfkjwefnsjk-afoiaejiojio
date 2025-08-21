//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define BUFFER_SIZE 256

// Function to sanitize the URL
void sanitize_url(const char *url, char *sanitized_url) {
    char valid_characters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[\]@!$&'()*+,;=";
    int i, j = 0;

    for (i = 0; url[i] != '\0' && i < MAX_URL_LENGTH; i++) {
        if (strchr(valid_characters, url[i]) || isalnum(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            sanitized_url[j++] = '%';
            sprintf(sanitized_url + j, "%02X", (unsigned char)url[i]);
            j += 2;
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized string
}

// Function to handle user input and sanitization process
void handle_sanitization() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Buffer for potentially larger encoded URL

    while (1) {
        printf("Enter a URL to sanitize (or type 'exit' to quit): ");
        fgets(url, MAX_URL_LENGTH, stdin);

        // Remove newline character if present
        url[strcspn(url, "\n")] = 0;

        if (strcmp(url, "exit") == 0) {
            printf("Exiting the URL sanitizer. Goodbye!\n");
            break;
        }

        sanitize_url(url, sanitized_url);
        printf("Sanitized URL: %s\n\n", sanitized_url);
    }
}

int main() {
    printf("Welcome to the URL Sanitizer!\n");
    printf("This tool will sanitize the URLs you provide by removing unsafe characters.\n\n");
    
    handle_sanitization();
    
    return 0;
}