//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

char *sanitize_url(const char *url) {
    char *sanitized_url = NULL;
    int sanitized_url_length = 0;
    int i, j;

    for (i = 0; i < strlen(url); i++) {
        if (isalnum(url[i]) || url[i] == '-') {
            sanitized_url_length++;
        }
    }

    sanitized_url = (char *) malloc(sanitized_url_length + 1);
    if (sanitized_url == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }

    j = 0;
    for (i = 0; i < strlen(url); i++) {
        if (isalnum(url[i]) || url[i] == '-') {
            sanitized_url[j] = tolower(url[i]);
            j++;
        }
    }

    sanitized_url[j] = '\0';

    return sanitized_url;
}

int main() {
    char url[MAX_URL_LENGTH];
    printf("Enter a URL to sanitize: ");
    fgets(url, MAX_URL_LENGTH, stdin);

    char *sanitized_url = sanitize_url(url);
    if (sanitized_url == NULL) {
        return 1;
    }

    printf("Sanitized URL: %s\n", sanitized_url);

    free(sanitized_url);
    return 0;
}