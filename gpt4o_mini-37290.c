//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define OUTPUT_BUFFER_SIZE 2048

void display_intro() {
    printf("=========================================\n");
    printf("         Retro C URL Sanitizer         \n");
    printf("=========================================\n");
    printf("  Clean your URLs from harmful characters\n");
    printf("=========================================\n");
}

int is_safe_char(char c) {
    // Allow alphanumeric characters and a few special characters common in URLs
    return (isalnum(c) || strchr("-._~:/?#[]@!$&'()*+,;=", c) != NULL);
}

void sanitize_url(const char *url, char *sanitized_url) {
    int j = 0; // index for sanitized_url
    for (int i = 0; i < strlen(url); i++) {
        if (is_safe_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            // Replace unsafe character with a placeholder
            sanitized_url[j++] = '_'; // replace unsafe char with an underscore for simplicity
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

void print_sanitized_url(const char *url) {
    char sanitized_url[OUTPUT_BUFFER_SIZE];
    sanitize_url(url, sanitized_url);
    
    printf("Original URL: %s\n", url);
    printf("Sanitized URL: %s\n", sanitized_url);
}

void get_user_input(char *url) {
    printf("Enter a URL to sanitize: ");
    fgets(url, MAX_URL_LENGTH, stdin);
    // Remove trailing newline
    size_t len = strlen(url);
    if (len > 0 && url[len - 1] == '\n') {
        url[len - 1] = '\0';
    }
}

int main() {
    char url[MAX_URL_LENGTH];

    display_intro();
    
    while (1) {
        get_user_input(url);
        
        if (strcmp(url, "exit") == 0) {
            break; // Exit the loop if the user enters 'exit'
        }

        print_sanitized_url(url);
        
        printf("\n");
    }

    printf("Exiting... Goodbye!\n");
    return 0;
}