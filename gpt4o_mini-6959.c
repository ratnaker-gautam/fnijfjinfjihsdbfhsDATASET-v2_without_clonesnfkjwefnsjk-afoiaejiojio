//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_.~:/?#@!$&'()*+,;="

// Function to check if a character is allowed in the URL
int is_allowed_char(char c) {
    return strchr(ALLOWED_CHARS, c) != NULL;
}

// Function to sanitize the URL
void sanitize_url(const char *input, char *output) {
    int j = 0;
    
    // Iterate through each character in the input
    for (int i = 0; input[i] != '\0'; i++) {
        char c = input[i];
        
        // Check if the character is allowed, if so, add it to the output
        if (is_allowed_char(c)) {
            output[j++] = c;
        } else {
            // Append a '%' followed by the hexadecimal value of the character
            j += snprintf(output + j, MAX_URL_LENGTH - j, "%%%02X", (unsigned char)c);
        }
    }
    
    output[j] = '\0'; // Null-terminate the sanitized string
}

// Function to get a URL from the user
void get_url(char *url) {
    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);
    
    // Remove the newline character from the input
    size_t len = strlen(url);
    if (len > 0 && url[len - 1] == '\n') {
        url[len - 1] = '\0';
    }
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Output size can be larger due to encoding
    
    // Get URL input from the user
    get_url(input_url);
    
    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);
    
    // Output the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);
    
    return 0;
}