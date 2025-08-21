//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

int is_valid_url_character(char c) {
    return (isalnum(c) || (c == '-') || (c == '.'));
}

void sanitize_url(char *url) {
    int i, j;
    int url_length = strlen(url);

    // Check if the URL is too long
    if (url_length > MAX_URL_LENGTH) {
        printf("Error: URL is too long.\n");
        exit(1);
    }

    // Check if the URL is valid
    for (i = 0; i < url_length; i++) {
        if (!is_valid_url_character(url[i])) {
            printf("Error: Invalid character in URL.\n");
            exit(1);
        }
    }

    // Check if the URL has a valid format
    if (url[0]!= 'h' || url[1]!= 't' || url[2]!= 't' || url[3]!= 'p' || url[4]!= ':' || url[5]!= '/' || url[6]!= '/') {
        printf("Error: Invalid URL format.\n");
        exit(1);
    }

    // Remove any leading slashes
    while (url[0] == '/') {
        for (j = 0; j < url_length - 1; j++) {
            url[j] = url[j + 1];
        }
        url_length--;
    }

    // Remove any trailing slashes
    while (url[url_length - 1] == '/') {
        url_length--;
    }
    url[url_length] = '\0';
}

int main() {
    char url[MAX_URL_LENGTH];

    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);
    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}