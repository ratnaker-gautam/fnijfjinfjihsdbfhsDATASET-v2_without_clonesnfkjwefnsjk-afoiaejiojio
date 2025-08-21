//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_URL_SIZE 2048

int is_valid_url_char(char c) {
    if (c >= 'a' && c <= 'z') {
        return 1;
    } else if (c >= 'A' && c <= 'Z') {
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
    int i = 0;
    while (url[i]!= '\0') {
        if (!is_valid_url_char(url[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

void sanitize_url(char *url) {
    int i = 0;
    while (url[i]!= '\0') {
        if (!is_valid_url_char(url[i])) {
            url[i] = '_';
        }
        i++;
    }
}

int main() {
    char url[MAX_URL_SIZE];
    printf("Enter a URL: ");
    fgets(url, MAX_URL_SIZE, stdin);
    if (is_valid_url(url)) {
        printf("Valid URL: %s\n", url);
    } else {
        sanitize_url(url);
        printf("Sanitized URL: %s\n", url);
    }
    return 0;
}