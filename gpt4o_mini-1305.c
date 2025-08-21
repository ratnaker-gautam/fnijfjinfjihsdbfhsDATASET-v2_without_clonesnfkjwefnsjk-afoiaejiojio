//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 2048

// Function to check if a character is safe in a URL
int is_safe_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~');
}

// Function to sanitize a URL
void sanitize_url(const char *input_url, char *output_url) {
    char *output_ptr = output_url;
    const char *input_ptr = input_url;

    while (*input_ptr) {
        if (is_safe_char(*input_ptr)) {
            *output_ptr++ = *input_ptr;
        } else {
            // If character is not safe, encode it to %HH format
            output_ptr += sprintf(output_ptr, "%%%.2X", (unsigned char)*input_ptr);
        }
        input_ptr++;
    }
    *output_ptr = '\0'; // Null-terminate the output string
}

// Function to read URL from the user
void read_url(char *url, size_t size) {
    printf("Enter a URL to sanitize: ");
    if (fgets(url, size, stdin)) {
        url[strcspn(url, "\n")] = 0; // Remove trailing newline
    }
}

// Function to print the sanitized URL
void print_sanitized_url(const char *output_url) {
    printf("Sanitized URL: %s\n", output_url);
}

// Main function
int main() {
    char input_url[BUFFER_SIZE];
    char sanitized_url[BUFFER_SIZE];

    read_url(input_url, sizeof(input_url));
    
    sanitize_url(input_url, sanitized_url);
    
    print_sanitized_url(sanitized_url);

    return 0;
}