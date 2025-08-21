//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 2048

int is_valid_url_char(char c) {
    if (isalnum(c) || c == '-' || c == '.' || c == '_' || c == '~' || c == ':' || c == '/' || c == '?' || c == '&' || c == '=' || c == '+' || c == '%') {
        return 1;
    }
    return 0;
}

int is_valid_url(char* url) {
    int i, j;
    for (i = 0, j = 0; url[i]!= '\0'; i++) {
        if (url[i] == '%') {
            if (!isxdigit(url[i + 1]) ||!isxdigit(url[i + 2])) {
                return 0;
            }
            i += 2;
        } else if (!is_valid_url_char(url[i])) {
            return 0;
        }
        j++;
        if (j > MAX_URL_LEN) {
            return 0;
        }
    }
    return 1;
}

void sanitize_url(char* url) {
    int i, j;
    for (i = 0, j = 0; url[i]!= '\0'; i++) {
        if (url[i] == '%') {
            if (!isxdigit(url[i + 1]) ||!isxdigit(url[i + 2])) {
                url[i] = '\0';
                break;
            }
            i += 2;
        } else if (!is_valid_url_char(url[i])) {
            url[i] = '\0';
            break;
        }
        if (j >= MAX_URL_LEN) {
            url[i] = '\0';
            break;
        }
        url[j++] = url[i];
    }
    url[j] = '\0';
}

int main() {
    char url[MAX_URL_LEN];
    printf("Enter a URL: ");
    fgets(url, MAX_URL_LEN, stdin);
    sanitize_url(url);
    if (is_valid_url(url)) {
        printf("Sanitized URL: %s\n", url);
    } else {
        printf("Invalid URL\n");
    }
    return 0;
}