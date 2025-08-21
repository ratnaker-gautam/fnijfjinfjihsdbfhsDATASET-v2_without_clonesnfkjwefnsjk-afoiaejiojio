//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    // Allow alphanumeric characters, '-', '_', '.', '~', '!', '*', "'", '(', ')', and reserved characters
    return (isalnum(c) || strchr("-_.~!*'();:@&=+$,/?#[]", c));
}

// Function to sanitize the URL
void sanitize_url(const char *input, char *output) {
    if (input == NULL || output == NULL) {
        fprintf(stderr, "Error: NULL input or output string.\n");
        return;
    }

    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (is_valid_url_char(input[i])) {
            output[j++] = input[i];
        } else {
            // Replace the invalid character with '%XX'
            j += snprintf(output + j, MAX_URL_LENGTH - j, "%%%02X", (unsigned char)input[i]);
        }
    }
    output[j] = '\0'; // Null terminate sanitized output
}

// Main function to demonstrate the sanitizer
int main() {
    char input[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("=========================================\n");
    printf("          URL Sanitizer Program         \n");
    printf("=========================================\n");
    printf("Please enter a URL to sanitize (max %d characters):\n", MAX_URL_LENGTH - 1);
    
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    // Remove trailing newline
    input[strcspn(input, "\n")] = 0;

    // Sanitize the input URL
    sanitize_url(input, sanitized_url);

    // Output the result
    printf("Original URL: %s\n", input);
    printf("Sanitized URL: %s\n", sanitized_url);
    
    printf("Thank you for using the URL Sanitizer! Stay safe online!\n");
    return EXIT_SUCCESS;
}