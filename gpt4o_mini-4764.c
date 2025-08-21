//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH 2048

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void remove_invalid_chars(char *url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; url[i] != '\0' && j < SANITIZED_URL_LENGTH - 1; i++) {
        if (isalnum(url[i]) || strchr(".:/-_?&%=", url[i])) {
            sanitized_url[j++] = url[i];
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

void print_guide() {
    printf("🎉 Welcome to the URL Sanitizer! 🎉\n");
    printf("Please enter a URL to sanitize (up to %d characters):\n", MAX_URL_LENGTH);
}

int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    // Display the fun guide!
    print_guide();

    // Get the URL input from the user
    fgets(url, MAX_URL_LENGTH, stdin);

    // Remove the newline character from fgets
    url[strcspn(url, "\n")] = 0;

    // Convert the URL to lowercase for uniformity
    to_lowercase(url);

    // Clean up the URL by removing invalid characters
    remove_invalid_chars(url, sanitized_url);

    // Display the sanitized URL
    printf("🎊 Hooray! Your sanitized URL is: %s 🎊\n", sanitized_url);

    return 0;
}