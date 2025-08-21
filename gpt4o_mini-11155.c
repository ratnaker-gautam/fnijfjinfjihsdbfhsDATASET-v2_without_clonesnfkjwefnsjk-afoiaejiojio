//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to normalize and sanitize URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; input_url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        // Convert to lowercase
        sanitized_url[j] = tolower(input_url[i]);

        // Replace space with '%20'
        if (sanitized_url[j] == ' ') {
            if (j + 3 >= MAX_URL_LENGTH - 1) break; // Check space for safety
            sanitized_url[j] = '%';
            sanitized_url[++j] = '2';
            sanitized_url[++j] = '0';
        } else if (!isalnum(sanitized_url[j]) && sanitized_url[j] != '-' && sanitized_url[j] != '_' && sanitized_url[j] != '.' && sanitized_url[j] != '~') {
            // Encode special characters
            if (j + 3 >= MAX_URL_LENGTH - 1) break; // Check encode size for safety
            snprintf(&sanitized_url[j], 4, "%%%02X", (unsigned char)sanitized_url[j]);
            j += 2; // Move position after encoded string
        }
        
        // Only move the index forward in cases we didn't encode the character
        j++;
    }
    sanitized_url[j] = '\0'; // Null-terminate the string
}

// Function to validate the sanitized URL
int is_valid_url(const char *sanitized_url) {
    // Simple validation: Check for scheme (http or https) and presence of "://"
    if (strncmp(sanitized_url, "http://", 7) == 0 || strncmp(sanitized_url, "https://", 8) == 0) {
        return 1; // Valid
    }
    return 0; // Invalid
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    // Input URL from the user
    printf("Enter a URL to be sanitized: ");
    fgets(input_url, MAX_URL_LENGTH, stdin);

    // Remove trailing newline character
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);
    
    // Validate the sanitized URL
    if (is_valid_url(sanitized_url)) {
        printf("Sanitized URL: %s\n", sanitized_url);
        printf("The URL is valid.\n");
    } else {
        printf("Sanitized URL: %s\n", sanitized_url);
        printf("The URL is invalid.\n");
    }

    return 0;
}