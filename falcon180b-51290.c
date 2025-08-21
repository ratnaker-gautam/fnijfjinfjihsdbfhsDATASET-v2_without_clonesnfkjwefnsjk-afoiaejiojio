//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_URL_LEN 2048

int is_valid_char(char c) {
    return (isalnum(c) || (c == '-') || (c == '.') || (c == '_'));
}

int is_valid_url(char* url) {
    int len = strlen(url);
    if (len <= 0 || len >= MAX_URL_LEN) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        if (!is_valid_char(url[i])) {
            return 0;
        }
    }
    return 1;
}

char* sanitize_url(char* url) {
    int len = strlen(url);
    char* sanitized_url = malloc(len + 1);
    if (sanitized_url == NULL) {
        return NULL;
    }
    for (int i = 0; i < len; i++) {
        if (is_valid_char(url[i])) {
            sanitized_url[i] = url[i];
        } else {
            sanitized_url[i] = '_';
        }
    }
    sanitized_url[len] = '\0';
    return sanitized_url;
}

int main() {
    char input[MAX_URL_LEN];
    printf("Enter a URL: ");
    fgets(input, MAX_URL_LEN, stdin);
    char* sanitized_url = sanitize_url(input);
    if (sanitized_url!= NULL) {
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        printf("Error: Invalid URL\n");
    }
    free(sanitized_url);
    return 0;
}