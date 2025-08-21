//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1024
#define MAX_OUTPUT_LENGTH 2048

int is_valid_character(char c) {
    return (isalnum(c) || (c == '.' || c == '-' || c == '_'));
}

int is_valid_url(char *url) {
    int i = 0;
    while (url[i]!= '\0') {
        if (!is_valid_character(url[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

int sanitize_url(char *input, char *output) {
    int i = 0, j = 0;
    while (input[i]!= '\0') {
        if (is_valid_character(input[i])) {
            output[j++] = input[i];
        }
        i++;
    }
    output[j] = '\0';
    return 1;
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_OUTPUT_LENGTH];

    printf("Enter a URL to sanitize: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    if (sanitize_url(input, output)) {
        printf("Sanitized URL: %s\n", output);
    } else {
        printf("Invalid URL\n");
    }

    return 0;
}