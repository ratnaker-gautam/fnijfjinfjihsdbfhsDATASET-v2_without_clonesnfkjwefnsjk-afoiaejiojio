//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a character is a valid URL character
int is_valid_char(char ch) {
    // Valid characters include alphanumeric, '-', '_', '.', '~', and reserved characters
    if (isalnum(ch) || ch == '-' || ch == '_' || ch == '.' || ch == '~') {
        return 1;
    }
    
    // Reserved characters in URLs
    char reserved_chars[] = ":/?#[]@!$&'()*+,;=";
    return strchr(reserved_chars, ch) != NULL;
}

// Function to sanitize the URL by encoding invalid characters
void sanitize_url(const char *input_url, char *sanitized_url) {
    int i = 0, j = 0;
    while (input_url[i] != '\0') {
        if (is_valid_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        } else {
            // Encode invalid characters as %XX
            sprintf(sanitized_url + j, "%%%02X", (unsigned char)input_url[i]);
            j += 3; // Move past the encoded representation (3 characters)
        }
        i++;
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

// Main function to demonstrate URL sanitization
int main() {
    char input_url[256];
    char sanitized_url[512];

    printf("Welcome to the Peaceful URL Sanitizer!\n");
    printf("Please enter the URL you wish to sanitize: ");
    
    // Get the input URL from user
    if (fgets(input_url, sizeof(input_url), stdin) == NULL) {
        fprintf(stderr, "Error reading URL.\n");
        return 1;
    }
    
    // Remove newline character if present
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }

    // Sanitize the input URL
    sanitize_url(input_url, sanitized_url);

    // Display the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    // Optional: Write sanitized URL to a file
    FILE *file = fopen("sanitized_url.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
        return 1;
    }
    fprintf(file, "Original URL: %s\n", input_url);
    fprintf(file, "Sanitized URL: %s\n", sanitized_url);
    fclose(file);

    printf("Your sanitized URL has been saved to 'sanitized_url.txt'\n");
    printf("Thank you for using the Peaceful URL Sanitizer. Have a great day!\n");

    return 0;
}