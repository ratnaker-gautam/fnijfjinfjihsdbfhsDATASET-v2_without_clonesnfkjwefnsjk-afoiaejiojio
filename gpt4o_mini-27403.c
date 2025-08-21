//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

void print_welcome_message() {
    printf("🎉 Welcome to the Happy URL Sanitizer! 🎉\n");
    printf("Here, we sanitize URLs to make them safe and sound!\n");
    printf("Let's get started! 💻\n\n");
}

void print_goodbye_message() {
    printf("\nThank you for using the Happy URL Sanitizer! 😊\n");
    printf("Have a fantastic day! 🌈\n");
}

int is_allowed_char(char c) {
    return strchr(ALLOWED_CHARS, c) != NULL;
}

void sanitize_url(const char *url, char *sanitized_url) {
    int i, j = 0;
    for (i = 0; url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (is_allowed_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            // Percent-encode the character
            j += sprintf(sanitized_url + j, "%%%02X", (unsigned char)url[i]);
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the string
}

void get_user_input(char *url) {
    printf("Enter the URL to sanitize (max length %d):\n", MAX_URL_LENGTH - 1);
    if (fgets(url, MAX_URL_LENGTH, stdin) != NULL) {
        url[strcspn(url, "\n")] = '\0'; // Remove newline character
    } else {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
}

int main() {
    print_welcome_message();

    char original_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    get_user_input(original_url);

    sanitize_url(original_url, sanitized_url);
    
    printf("\n🔍 Original URL: %s\n", original_url);
    printf("✅ Sanitized URL: %s\n", sanitized_url);
    
    print_goodbye_message();
    return 0;
}