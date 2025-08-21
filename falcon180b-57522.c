//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048

bool is_valid_url_char(char c) {
    if (isalnum(c)) {
        return true;
    }
    switch (c) {
        case '.':
        case '-':
        case '_':
        case '~':
        case '!':
        case '$':
        case '&':
        case '\'':
        case '(':
        case ')':
        case '*':
        case '+':
        case ',':
        case ';':
        case ':':
        case '@':
        case '=':
        case '%':
        case '?':
        case '#':
            return true;
        default:
            return false;
    }
}

bool is_valid_url(char* url) {
    int i = 0;
    while (url[i]) {
        if (!is_valid_url_char(url[i])) {
            return false;
        }
        i++;
    }
    return true;
}

int main() {
    char url[MAX_URL_LENGTH];
    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);
    if (is_valid_url(url)) {
        printf("Valid URL.\n");
    } else {
        printf("Invalid URL.\n");
    }
    return 0;
}