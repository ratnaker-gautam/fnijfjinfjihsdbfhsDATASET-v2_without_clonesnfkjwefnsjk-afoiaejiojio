//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// An array of potentially malicious characters
const char *bad_chars[] = {
    "{", "}", "(", ")", "[", "]", "<", ">", "/", "\\", "*", "%", ";"
};

// The Sherlock Holmes URL sanitizer
char *sanitize_url(const char *url) {
    // Allocate memory for the sanitized URL
    char *sanitized_url = malloc(strlen(url) + 1);
    if (!sanitized_url) {
        return NULL;
    }

    // Copy the URL into the sanitized URL
    strcpy(sanitized_url, url);

    // Loop through the array of potentially malicious characters
    for (int i = 0; i < sizeof(bad_chars) / sizeof(char *); i++) {
        // Find all occurrences of the current malicious character in the sanitized URL
        char *pos = strstr(sanitized_url, bad_chars[i]);

        // While there are still malicious characters in the sanitized URL
        while (pos) {
            // Replace the malicious character with a space
            *pos = ' ';

            // Find the next occurrence of the current malicious character
            pos = strstr(pos + 1, bad_chars[i]);
        }
    }

    // Return the sanitized URL
    return sanitized_url;
}

int main() {
    // The URL to be sanitized
    const char *url = "http://www.example.com/script.php?name=Sherlock Holmes&age=42";

    // Sanitize the URL
    char *sanitized_url = sanitize_url(url);

    // Print the original and sanitized URLs
    printf("Original URL: %s\n", url);
    printf("Sanitized URL: %s\n", sanitized_url);

    // Free the memory allocated for the sanitized URL
    free(sanitized_url);

    return 0;
}