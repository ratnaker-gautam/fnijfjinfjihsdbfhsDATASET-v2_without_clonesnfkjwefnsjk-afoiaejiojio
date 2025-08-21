//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2083
#define ALLOWED_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="
#define DISALLOWED_CHARS "!\"\%\\^`{|}<>"

void sanitize_url(const char *input_url, char *output_url) {
    size_t output_index = 0;
    size_t input_length = strlen(input_url);

    for (size_t i = 0; i < input_length && output_index < MAX_URL_LENGTH - 1; i++) {
        char current_char = input_url[i];
        
        // Check if the character is allowed
        if (strchr(ALLOWED_CHARS, current_char) != NULL) {
            output_url[output_index++] = current_char;
        } 
        // Encode disallowed characters
        else if (strchr(DISALLOWED_CHARS, current_char) != NULL) {
            sprintf(output_url + output_index, "%%%02X", (unsigned char)current_char);
            output_index += 3;
        } 
        // Skip any other characters
        else {
            continue;
        }
    }

    output_url[output_index] = '\0'; // Null terminate the sanitized URL
}

void prompt_user(char *url_buffer, size_t buffer_size) {
    printf("Please enter a URL (max %zu characters): ", buffer_size - 1);
    fgets(url_buffer, buffer_size, stdin);
    
    // Remove the trailing newline character, if it exists
    size_t len = strlen(url_buffer);
    if (len > 0 && url_buffer[len - 1] == '\n') {
        url_buffer[len - 1] = '\0';
    }
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    // Prompt user for URL input
    prompt_user(input_url, sizeof(input_url));

    // Perform URL sanitization
    sanitize_url(input_url, sanitized_url);

    // Display the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}