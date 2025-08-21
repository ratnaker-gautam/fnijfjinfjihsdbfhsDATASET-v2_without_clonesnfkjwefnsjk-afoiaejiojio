//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

int is_valid_url_char(char ch) {
    if (isalnum(ch) || ch == '-' || ch == '.' || ch == '_' || ch == '~' || ch == '/' || ch == '?' || ch == '&' || ch == '=' || ch == '+' || ch == '%') {
        return 1;
    }
    return 0;
}

int is_valid_url(char* url) {
    int i = 0;
    char* scheme = "http://";
    char* host = "www.example.com";
    char* path = "/path/to/page.html";
    char* query = "?query=string";
    char* fragment = "#fragment";
    int url_length = strlen(url);

    if (url_length > MAX_URL_LENGTH) {
        return 0;
    }

    if (strncmp(url, scheme, strlen(scheme)) == 0) {
        i += strlen(scheme);
    } else {
        return 0;
    }

    if (strncmp(url + i, host, strlen(host))!= 0) {
        return 0;
    }

    i += strlen(host);

    if (url[i]!= '/') {
        return 0;
    }

    if (strstr(url + i, path) == NULL) {
        return 0;
    }

    if (strstr(url + i, query)!= NULL) {
        i += strlen(query);
    }

    if (strstr(url + i, fragment)!= NULL) {
        i += strlen(fragment);
    }

    while (i < url_length && is_valid_url_char(url[i])) {
        i++;
    }

    if (i < url_length) {
        return 0;
    }

    return 1;
}

int main() {
    char* url = "http://www.example.com/path/to/page.html?query=string#fragment";
    int result = is_valid_url(url);

    if (result == 1) {
        printf("Valid URL\n");
    } else {
        printf("Invalid URL\n");
    }

    return 0;
}