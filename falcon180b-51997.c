//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 4096

char *sanitize_url(char *url) {
    char *sanitized_url = NULL;
    int sanitized_url_length = 0;
    int i, j;

    for (i = 0; i < strlen(url); i++) {
        if (isalnum(url[i]) || url[i] == '-') {
            sanitized_url_length++;
        }
    }

    sanitized_url = malloc(sanitized_url_length + 1);
    if (sanitized_url == NULL) {
        return NULL;
    }

    for (i = 0, j = 0; i < strlen(url); i++) {
        if (isalnum(url[i]) || url[i] == '-') {
            sanitized_url[j++] = tolower(url[i]);
        }
    }

    sanitized_url[j] = '\0';

    return sanitized_url;
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char *sanitized_url;

    printf("Enter a URL to sanitize: ");
    fgets(input_url, MAX_URL_LENGTH, stdin);

    sanitized_url = sanitize_url(input_url);

    if (sanitized_url == NULL) {
        printf("Sanitization failed.\n");
    } else {
        printf("Sanitized URL: %s\n", sanitized_url);
    }

    free(sanitized_url);

    return 0;
}