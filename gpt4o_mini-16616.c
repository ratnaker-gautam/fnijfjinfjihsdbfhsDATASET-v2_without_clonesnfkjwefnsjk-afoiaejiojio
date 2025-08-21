//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is allowed in a URL
int is_valid_url_char(char ch) {
    return isalnum(ch) || strchr("-_.~:/?#[]@!$&'()*+,;=", ch);
}

// Function to sanitize the URL by encoding invalid characters
char *sanitize_url(const char *url) {
    char *sanitized_url = (char *)malloc(MAX_URL_LENGTH);
    if (!sanitized_url) {
        perror("Failed to allocate memory for sanitized URL");
        exit(EXIT_FAILURE);
    }

    char *p = sanitized_url;
    const char *start = url;

    while (*start) {
        if (is_valid_url_char(*start)) {
            *p++ = *start;
        } else {
            p += sprintf(p, "%%%02X", (unsigned char)*start);
        }
        start++;
    }

    *p = '\0';
    return sanitized_url;
}

// Function to read URL input from the user
void read_url(char *url_input) {
    printf("Enter a URL: ");
    if (fgets(url_input, MAX_URL_LENGTH, stdin) == NULL) {
        perror("Error reading URL input");
        exit(EXIT_FAILURE);
    }

    // Remove trailing newline
    url_input[strcspn(url_input, "\n")] = '\0';
}

// Function to display the original and sanitized URL
void display_urls(const char *original, const char *sanitized) {
    printf("Original URL: %s\n", original);
    printf("Sanitized URL: %s\n", sanitized);
}

int main() {
    char url_input[MAX_URL_LENGTH];

    // Step 1: Read the URL from the user
    read_url(url_input);

    // Step 2: Sanitize the URL
    char *sanitized_url = sanitize_url(url_input);

    // Step 3: Display the results
    display_urls(url_input, sanitized_url);

    // Cleanup
    free(sanitized_url);

    return 0;
}