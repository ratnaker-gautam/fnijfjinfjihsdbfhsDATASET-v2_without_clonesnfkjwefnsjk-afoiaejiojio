//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 4096

int is_valid_char(char c) {
    if (c >= 'A' && c <= 'Z') {
        return 1;
    } else if (c >= 'a' && c <= 'z') {
        return 1;
    } else if (c >= '0' && c <= '9') {
        return 1;
    } else if (c == '-' || c == '_' || c == '.' || c == '~') {
        return 1;
    } else {
        return 0;
    }
}

int is_valid_url(char *url) {
    int i;
    for (i = 0; i < strlen(url); i++) {
        if (!is_valid_char(url[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];
    int input_url_length;

    printf("Enter a URL to sanitize: ");
    fgets(input_url, MAX_URL_LENGTH, stdin);
    input_url_length = strlen(input_url);

    if (is_valid_url(input_url)) {
        strcpy(sanitized_url, input_url);
    } else {
        printf("Invalid URL entered. Please enter a valid URL.\n");
        return 1;
    }

    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}