//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_URL_LENGTH 2048

int is_valid_char(char c) {
    if (isalnum(c) || c == '-') {
        return 1;
    }
    return 0;
}

int is_valid_url(char *url) {
    int i = 0;
    while (url[i]) {
        if (!is_valid_char(url[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

void sanitize_url(char *url) {
    int i = 0, j = 0;
    while (url[i]) {
        if (isalnum(url[i])) {
            url[j++] = tolower(url[i]);
        }
        i++;
    }
    url[j] = '\0';
}

int main() {
    char url[MAX_URL_LENGTH];
    printf("Enter URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);

    if (is_valid_url(url)) {
        printf("Valid URL.\n");
        sanitize_url(url);
        printf("Sanitized URL: %s\n", url);
    } else {
        printf("Invalid URL.\n");
    }

    return 0;
}