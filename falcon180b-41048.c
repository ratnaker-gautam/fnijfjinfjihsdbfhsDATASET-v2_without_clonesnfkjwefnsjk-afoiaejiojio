//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 2048
#define UNSAFE_CHARS "\\\"<>^`"

int is_unsafe_char(char c) {
    char *unsafe_chars = UNSAFE_CHARS;
    while (*unsafe_chars!= '\0') {
        if (c == *unsafe_chars) {
            return 1;
        }
        unsafe_chars++;
    }
    return 0;
}

int is_valid_url(char *url) {
    if (strlen(url) <= 0 || strlen(url) > MAX_URL_LEN) {
        return 0;
    }
    char *ptr = url;
    while (*ptr!= '\0') {
        if (is_unsafe_char(*ptr)) {
            return 0;
        }
        ptr++;
    }
    return 1;
}

void sanitize_url(char *url) {
    char *ptr = url;
    while (*ptr!= '\0') {
        if (is_unsafe_char(*ptr)) {
            *ptr = '_';
        }
        ptr++;
    }
}

int main() {
    char url[MAX_URL_LEN];
    printf("Enter a URL: ");
    fgets(url, MAX_URL_LEN, stdin);
    url[strcspn(url, "\n")] = '\0';

    if (is_valid_url(url)) {
        printf("URL is valid.\n");
    } else {
        printf("URL is invalid.\n");
        sanitize_url(url);
        printf("Sanitized URL: %s\n", url);
    }

    return 0;
}