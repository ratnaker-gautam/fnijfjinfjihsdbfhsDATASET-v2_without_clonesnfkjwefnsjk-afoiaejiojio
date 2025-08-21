//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048

bool is_valid_url_character(char c) {
    if (isalnum(c)) {
        return true;
    } else if (c == '-' || c == '.' || c == '_' || c == '~' || c == '/') {
        return true;
    } else {
        return false;
    }
}

bool is_valid_url(char* url) {
    if (strlen(url) > MAX_URL_LENGTH) {
        return false;
    }
    for (int i = 0; i < strlen(url); i++) {
        if (!is_valid_url_character(url[i])) {
            return false;
        }
    }
    return true;
}

int main() {
    char input_url[MAX_URL_LENGTH];
    printf("Enter a URL: ");
    fgets(input_url, MAX_URL_LENGTH, stdin);
    int input_url_length = strlen(input_url);
    if (input_url_length > 0 && input_url[input_url_length - 1] == '\n') {
        input_url[input_url_length - 1] = '\0';
    }
    char sanitized_url[MAX_URL_LENGTH];
    sanitized_url[0] = '\0';
    for (int i = 0; i < input_url_length; i++) {
        if (is_valid_url_character(input_url[i])) {
            strncat(sanitized_url, &input_url[i], 1);
        }
    }
    if (is_valid_url(sanitized_url)) {
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        printf("Invalid URL!\n");
    }
    return 0;
}