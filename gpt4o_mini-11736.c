//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

void print_title() {
    printf("\n");
    printf("**************************************************\n");
    printf("          Welcome to the Artistic URL Sanitizer!  \n");
    printf("**************************************************\n");
}

void print_instructions() {
    printf("\nEnter your URL, and we'll sanitize it for your artistic needs:\n");
}

int is_allowed_char(char c) {
    return strchr(ALLOWED_CHARS, c) != NULL;
}

void sanitize_url(const char *input, char *output) {
    int output_index = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        char c = input[i];
        if (is_allowed_char(c)) {
            output[output_index++] = c;
        } else {
            // Replace unallowed characters with '%XX'
            output_index += sprintf(output + output_index, "%%%02X", (unsigned char)c);
        }
    }
    output[output_index] = '\0'; // Null-terminate the sanitized string
}

void display_result(const char *sanitized_url) {
    printf("\nHere is your sanitized URL:\n");
    printf("%s\n", sanitized_url);
    printf("**************************************************\n");
}

int main() {
    print_title();
    
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Enough space to accommodate encoded characters

    print_instructions();
    printf("Input URL: ");
    fgets(input_url, sizeof(input_url), stdin);
    input_url[strcspn(input_url, "\n")] = 0; // Remove trailing newline

    sanitize_url(input_url, sanitized_url);
    display_result(sanitized_url);

    return EXIT_SUCCESS;
}