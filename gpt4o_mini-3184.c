//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define MAX_URLS 100

// Function to check if a character is allowed in a URL
int is_allowed_char(char c) {
    // A character is considered valid if it's alphanumeric or one of these: - _ . ~ : / ? # @ !
    return isalnum(c) || strchr("-_.~:/?#@!", c);
}

// Function to sanitize a single URL
void sanitize_url(const char *url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (is_allowed_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            // Here begins the magic of escaping characters!
            sprintf(sanitized_url + j, "%%%02X", (unsigned char)url[i]);
            j += 3; // Move ahead by 3 for the escaped character
        }
    }
    sanitized_url[j] = '\0'; // Terminate the sanitized string
}

// Function to display the results
void display_sanitized_urls(const char sanitized_urls[][MAX_URL_LENGTH], int count) {
    printf("\n--- Sanitized URLs ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, sanitized_urls[i]);
    }
}

int main() {
    char urls[MAX_URLS][MAX_URL_LENGTH];
    char sanitized_urls[MAX_URLS][MAX_URL_LENGTH];
    int url_count = 0;
    char input[MAX_URL_LENGTH];

    printf("Welcome to the URL Sanitizer! 🎉\n");
    printf("Press 'q' anytime to quit.\n\n");

    while (1) {
        printf("Enter a URL (or 'q' to finish): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // Removing trailing newline character

        if (strcmp(input, "q") == 0) {
            break; // Exit if user wants to quit
        }

        if (url_count >= MAX_URLS) {
            printf("Maximum URL limit reached! Can't accept more URLs.\n");
            continue;
        }

        strcpy(urls[url_count++], input); // Store the user input URL
    }

    // Sanitize each URL entered
    for (int i = 0; i < url_count; i++) {
        sanitize_url(urls[i], sanitized_urls[i]);
    }

    // Display all sanitized URLs
    display_sanitized_urls(sanitized_urls, url_count);

    printf("\nThank you for using the URL Sanitizer! 🚀\n");
    return 0;
}