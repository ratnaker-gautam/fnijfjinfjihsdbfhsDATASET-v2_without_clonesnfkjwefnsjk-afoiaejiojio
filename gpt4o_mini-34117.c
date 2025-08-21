//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 2048

void sanitize_url(const char *input, char *output) {
    const char *allowed_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;=";
    size_t j = 0;

    // Check for HTTP or HTTPS prefix
    if (strncmp(input, "http://", 7) != 0 && strncmp(input, "https://", 8) != 0){
        snprintf(output, MAX_URL_LEN, "Invalid URL: Must start with http:// or https://");
        return;
    }
    
    // Loop through each character in the input
    for (size_t i = 0; input[i] != '\0' && j < MAX_URL_LEN - 1; i++) {
        if (strchr(allowed_chars, input[i]) != NULL) {
            output[j++] = input[i];
        }
        else if (input[i] == ' ') {
            // Encode spaces as %20
            if (j + 3 < MAX_URL_LEN - 1) {
                output[j++] = '%';
                output[j++] = '2';
                output[j++] = '0';
            }
        }
    }
    output[j] = '\0';
}

int main() {
    char input[MAX_URL_LEN];
    char sanitized[MAX_URL_LEN];

    printf("Enter a URL (must start with http:// or https://): ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';
        
        sanitize_url(input, sanitized);
        
        if (strncmp(sanitized, "Invalid URL:", 12) != 0) {
            printf("Sanitized URL: %s\n", sanitized);
        } else {
            printf("%s\n", sanitized);
        }
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}