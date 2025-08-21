//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    const char *valid_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                              "abcdefghijklmnopqrstuvwxyz"
                              "0123456789"
                              "-_.~!$&'()*+,;=:";
    return strchr(valid_chars, c) != NULL || isalnum(c);
}

// Function to sanitize a given URL
void sanitize_url(const char *url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (is_valid_url_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            // Encode the character in hexadecimal format
            j += snprintf(sanitized_url + j, MAX_URL_LENGTH - j, "%%%02X", (unsigned char)url[i]);
        }
    }
    sanitized_url[j] = '\0';  // Null-terminate the sanitized URL
}

// Function to read input from the user
void read_url(char *url) {
    printf("Enter a URL (max length %d): ", MAX_URL_LENGTH - 1);
    if (fgets(url, MAX_URL_LENGTH, stdin) != NULL) {
        size_t len = strlen(url);
        if (len > 0 && url[len - 1] == '\n') {
            url[len - 1] = '\0';  // Remove trailing newline
        }
    } else {
        perror("Failed to read URL");
        exit(EXIT_FAILURE);
    }
}

// Main function to execute the URL sanitizer
int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    // Read the URL from user
    read_url(url);
    
    // Sanitize the URL
    sanitize_url(url, sanitized_url);
    
    // Output the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    // Inform the user about the process completion
    printf("URL sanitization completed successfully.\n");
    return 0;
}