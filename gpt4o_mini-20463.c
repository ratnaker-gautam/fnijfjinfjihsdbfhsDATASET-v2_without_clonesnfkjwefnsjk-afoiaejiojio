//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: funny
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_URL_LENGTH 1024

void introduce_sanitizer() {
    printf("Welcome to the Wacky URL Sanitizer 3000!\n");
    printf("We specialize in making your URLs safe, clean, and utterly boring!\n\n");
}

int is_safe_char(char c) {
    // A very strict filter, only allowing alphanumerics, the standard URL characters, and the magic underscore!
    return isalnum(c) || c == '-' || c == '.' || c == '_' || c == '~' || c == ':' || c == '/' || c == '?'
           || c == '&' || c == '=' || c == '#' || c == '+';
}

void sanitize_url(const char *input_url, char *output_url) {
    // Our brave knights who will scrub the URL clean
    int j = 0;
    for (int i = 0; i < strlen(input_url); i++) {
        if (is_safe_char(input_url[i])) {
            output_url[j++] = input_url[i];
        } else {
            printf("Warning! We found an unsafe character: '%c' at position %d. It's banished!\n", 
                   input_url[i], i);
        }
    }
    output_url[j] = '\0';
}

void humorous_sign_off() {
    printf("\nThank you for using the Wacky URL Sanitizer 3000!\n");
    printf("Remember: If your URL had a mustache, it'd be twice as safe!\n");
}

int main() {
    introduce_sanitizer();
    
    char input_url[MAX_URL_LENGTH];
    char output_url[MAX_URL_LENGTH];

    printf("Please enter a URL to sanitize: ");
    fgets(input_url, MAX_URL_LENGTH, stdin);
    input_url[strcspn(input_url, "\n")] = 0; // Remove trailing newline

    printf("Sanitizing your URL... \n");
    sanitize_url(input_url, output_url);
    
    printf("Here’s your sanitized URL (drumroll please):\n");
    printf("%s\n", output_url);

    humorous_sign_off();
    return 0;
}