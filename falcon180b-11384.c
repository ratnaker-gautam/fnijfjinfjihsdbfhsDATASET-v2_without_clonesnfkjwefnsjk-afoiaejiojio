//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

int is_valid_url_character(char c) {
    return (isalnum(c) || c == '-' || c == '.' || c == '_' || c == '~' || c == '/');
}

int is_valid_url(char *url) {
    int length = strlen(url);
    if (length == 0 || length > MAX_URL_LENGTH) {
        return 0;
    }

    char *p = url;
    while (*p!= '\0') {
        if (!is_valid_url_character(*p)) {
            return 0;
        }
        p++;
    }

    return 1;
}

void sanitize_url(char *input, char *output) {
    int input_length = strlen(input);
    int output_length = 0;

    char *p = input;
    while (*p!= '\0') {
        if (is_valid_url_character(*p)) {
            output[output_length++] = *p;
        }
        p++;
    }

    output[output_length] = '\0';
}

int main() {
    char input[MAX_URL_LENGTH];
    char output[MAX_URL_LENGTH];

    printf("Enter a URL: ");
    fgets(input, MAX_URL_LENGTH, stdin);

    if (is_valid_url(input)) {
        printf("Valid URL.\n");
    } else {
        sanitize_url(input, output);
        printf("Sanitized URL: %s\n", output);
    }

    return 0;
}