//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_URL_LEN 2048

int is_valid_url(const char *url) {
    int i, j;
    int state = 0;
    int len = strlen(url);
    for (i = 0; i < len; i++) {
        if (url[i] == '%') {
            if (i + 2 >= len) {
                return 0;
            }
            char hex[3] = {0};
            hex[0] = tolower(url[i + 1]);
            hex[1] = tolower(url[i + 2]);
            if (!isxdigit(hex[0]) ||!isxdigit(hex[1])) {
                return 0;
            }
            i += 2;
        }
        else if (!isalnum(url[i])) {
            if (url[i]!= '-') {
                return 0;
            }
        }
        else {
            state = 1;
        }
    }
    if (state == 0) {
        return 0;
    }
    return 1;
}

int main() {
    char input[MAX_URL_LEN];
    printf("Enter a URL: ");
    fgets(input, MAX_URL_LEN, stdin);
    int len = strlen(input);
    if (len == 0) {
        printf("Error: empty input.\n");
        return 1;
    }
    char *url = strtok(input, " \t\r\n");
    if (url == NULL) {
        printf("Error: no URL found.\n");
        return 1;
    }
    if (!is_valid_url(url)) {
        printf("Error: invalid URL.\n");
        return 1;
    }
    printf("Valid URL: %s\n", url);
    return 0;
}