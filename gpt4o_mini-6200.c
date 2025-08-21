//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1024

void display_welcome_message() {
    printf("Welcome to the Great URL Sanitizer!\n");
    printf("In this realm, we cleanse URLs of foul characters.\n");
    printf("Only the pure shall remain.\n\n");
}

void show_usage() {
    printf("Usage: Enter a URL, and we shall purify it for you!\n");
}

void sanitize_url(const char *input, char *output) {
    char *ptr = output;
    while (*input) {
        if (isalnum((unsigned char)*input) || 
            *input == '-' || 
            *input == '_' || 
            *input == '.' || 
            *input == '~' || 
            *input == ':' || 
            *input == '/' || 
            *input == '?' || 
            *input == '#' || 
            *input == '[' || 
            *input == ']' || 
            *input == '@' || 
            *input == '!' || 
            *input == '$' || 
            *input == '&' || 
            *input == '\'' || 
            *input == '(' || 
            *input == ')' || 
            *input == '*' || 
            *input == '+' || 
            *input == ',' || 
            *input == ';' || 
            *input == '=' || 
            *input == '%' || 
            *input == ' ') {
                *ptr++ = *input;
        } else {
            // Characters that need to be replaced can be logged if needed
            printf("Beware! Foul character detected: '%c', it shall be purged!\n", *input);
        }
        input++;
    }
    *ptr = '\0'; // Null terminate the sanitized string
}

int main() {
    display_welcome_message();
    show_usage();

    char input_url[MAX_LENGTH];
    char sanitized_url[MAX_LENGTH];

    printf("Speak now, brave soul! Enter the URL you wish to purify: ");
    if (fgets(input_url, sizeof(input_url), stdin) == NULL) {
        printf("Alas! No input detected!\n");
        return 1;
    }

    // Remove newline character if present
    size_t length = strlen(input_url);
    if (length > 0 && input_url[length - 1] == '\n') {
        input_url[length - 1] = '\0';
    }

    // Sanitize the input URL
    sanitize_url(input_url, sanitized_url);

    printf("The purified URL, fit for royal eyes, is:\n");
    printf("%s\n", sanitized_url);

    return 0;
}