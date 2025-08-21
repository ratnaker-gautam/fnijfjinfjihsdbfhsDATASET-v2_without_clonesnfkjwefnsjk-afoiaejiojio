//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define EMAIL_MAX_LENGTH 100
#define URL_MAX_LENGTH 2083

// Function to eliminate non-alphanumeric characters
void sanitize_input(char *input) {
    char sanitized[MAX_LENGTH];
    int j = 0;

    for(int i = 0; input[i] != '\0' && i < MAX_LENGTH; i++) {
        if (isalnum(input[i]) || input[i] == '-' || input[i] == '_') {
            sanitized[j++] = input[i];
        } else {
            // Log the discarded characters to avoid silent drops
            printf("Discarding non-safe character: '%c'\n", input[i]);
        }
    }
    sanitized[j] = '\0';
    strcpy(input, sanitized);
}

// Function to validate an email address
int validate_email(const char *email) {
    const char *at = strchr(email, '@');
    const char *dot = strrchr(email, '.');

    if (!at || !dot || at > dot) {
        return 0; // Invalid email
    }

    return 1; // Valid email
}

// Function to validate a URL
int validate_url(const char *url) {
    if (strstr(url, "http://") == url || strstr(url, "https://") == url) {
        return 1; // Valid URL
    }
    return 0; // Invalid URL
}

// Main function
int main() {
    char user_input[MAX_LENGTH];
    
    // Get user string input
    printf("Enter a string (only alphanumeric characters will be accepted): ");
    fgets(user_input, sizeof(user_input), stdin);
    user_input[strcspn(user_input, "\n")] = 0; // Remove the newline character

    sanitize_input(user_input);
    printf("Sanitized string: '%s'\n", user_input);

    // Get user email input
    char user_email[EMAIL_MAX_LENGTH];
    printf("Enter your email address: ");
    fgets(user_email, sizeof(user_email), stdin);
    user_email[strcspn(user_email, "\n")] = 0; // Remove the newline character

    sanitize_input(user_email);
    if (validate_email(user_email)) {
        printf("Valid email: '%s'\n", user_email);
    } else {
        printf("Invalid email address format.\n");
    }

    // Get user URL input
    char user_url[URL_MAX_LENGTH];
    printf("Enter a URL starting with http:// or https://: ");
    fgets(user_url, sizeof(user_url), stdin);
    user_url[strcspn(user_url, "\n")] = 0; // Remove the newline character

    sanitize_input(user_url);
    if (validate_url(user_url)) {
        printf("Valid URL: '%s'\n", user_url);
    } else {
        printf("Invalid URL format. Make sure it starts with http:// or https://.\n");
    }

    return 0;
}