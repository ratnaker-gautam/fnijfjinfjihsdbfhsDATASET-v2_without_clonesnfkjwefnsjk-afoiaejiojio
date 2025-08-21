//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define VALID_SCHEMES "http://\nhttps://\nftp://"

void print_instructions() {
    printf("Welcome to the URL Sanitizer!\n");
    printf("Please enter a URL to be sanitized.\n");
    printf("For example:\n");
    printf("http://www.example.com/somepage\n\n");
    printf("Valid schemes are: %s\n", VALID_SCHEMES);
}

int is_valid_scheme(const char *url) {
    return strncmp(url, "http://", 7) == 0 || 
           strncmp(url, "https://", 8) == 0 || 
           strncmp(url, "ftp://", 6) == 0;
}

void sanitize_url(const char *input, char *output) {
    int i, j = 0;
    for (i = 0; input[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        char current_char = input[i];
        
        if (isalnum(current_char) || 
            strchr("-._~:/?#[]@!$&'()*+,;=", current_char)) {
            output[j++] = current_char;
        }
    }
    output[j] = '\0';
    
    // Ensure it's a valid scheme
    if (!is_valid_scheme(output)) {
        printf("Error: URL does not start with a valid scheme.\n");
        strcpy(output, "");
    }
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    print_instructions();
    
    printf("Enter your URL: ");
    if (fgets(input_url, sizeof(input_url), stdin) == NULL) {
        printf("Error reading input.\n");
        return 1;
    }
    
    // Remove newline character, if present
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }
    
    sanitize_url(input_url, sanitized_url);

    if (strlen(sanitized_url) > 0) {
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        printf("No valid URL generated.\n");
    }

    return 0;
}