//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

int is_valid_url_char(char ch) {
    if (isalnum(ch)) {
        return 1;
    } else if (ch == '-') {
        return 1;
    } else if (ch == '.') {
        return 1;
    } else if (ch == '_') {
        return 1;
    } else if (ch == '~') {
        return 1;
    } else if (ch == '/') {
        return 1;
    } else if (ch == '?') {
        return 1;
    } else if (ch == '&') {
        return 1;
    } else if (ch == '=') {
        return 1;
    } else if (ch == '+') {
        return 1;
    } else if (ch == '%') {
        return 1;
    }
    return 0;
}

void sanitize_url(char *url) {
    int i = 0;
    while (url[i]) {
        if (!is_valid_url_char(url[i])) {
            url[i] = '%';
            i++;
            sprintf(&url[i], "%02X", url[i]);
            i += 2;
        }
        i++;
    }
    url[i] = '\0';
}

int main() {
    char url[MAX_URL_LENGTH];
    printf("Enter URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);
    sanitize_url(url);
    printf("Sanitized URL: %s\n", url);
    return 0;
}