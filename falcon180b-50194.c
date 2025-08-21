//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: brave
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

int is_valid_character(char c) {
    return (isalnum(c) || (c == '-') || (c == '.') || (c == '_'));
}

int is_valid_url(char* url) {
    int i = 0;
    while (url[i]!= '\0') {
        if (!is_valid_character(url[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

void sanitize_url(char* url) {
    int i = 0;
    while (url[i]!= '\0') {
        if (!is_valid_character(url[i])) {
            url[i] = '_';
        }
        i++;
    }
}

int main() {
    char input_url[MAX_URL_LENGTH];
    printf("Enter a URL to sanitize: ");
    fgets(input_url, MAX_URL_LENGTH, stdin);

    int input_url_length = strlen(input_url);
    if (input_url_length >= MAX_URL_LENGTH) {
        printf("Error: Input URL is too long.\n");
        return 1;
    }

    char sanitized_url[MAX_URL_LENGTH];
    strcpy(sanitized_url, input_url);
    sanitize_url(sanitized_url);

    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}