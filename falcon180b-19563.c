//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

int is_valid_url_character(char c) {
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == '!' || c == '$' || c == '&' || c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' || c == ',') {
        return 1;
    }
    return 0;
}

int is_valid_url(char* url) {
    int i = 0;
    while (url[i]!= '\0') {
        char c = tolower(url[i]);
        if (!is_valid_url_character(c)) {
            return 0;
        }
        i++;
    }
    return 1;
}

void sanitize_url(char* url) {
    int i = 0;
    while (url[i]!= '\0') {
        char c = tolower(url[i]);
        if (is_valid_url_character(c)) {
            url[i] = c;
        } else {
            url[i] = '%';
            i++;
            url[i] = '2';
            i++;
            url[i] = '0';
            i++;
            url[i] = '%';
            i++;
        }
        i++;
    }
}

int main() {
    char input[MAX_URL_LENGTH];
    printf("Enter a URL: ");
    fgets(input, MAX_URL_LENGTH, stdin);
    if (is_valid_url(input)) {
        printf("Valid URL.\n");
    } else {
        sanitize_url(input);
        printf("Sanitized URL: %s\n", input);
    }
    return 0;
}