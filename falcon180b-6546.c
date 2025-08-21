//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_URL_LENGTH 1000

int is_valid_url(char *url);
char *sanitize_url(char *url);

int main() {
    char url[MAX_URL_LENGTH];
    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);

    // remove newline character
    url[strcspn(url, "\n")] = '\0';

    char *sanitized_url = sanitize_url(url);
    if (sanitized_url == NULL) {
        printf("Invalid URL.\n");
        return 1;
    }

    printf("Sanitized URL: %s\n", sanitized_url);
    free(sanitized_url);
    return 0;
}

int is_valid_url(char *url) {
    if (strlen(url) == 0) {
        return 0;
    }

    char *scheme = strtok(url, "://");
    if (scheme == NULL) {
        return 0;
    }

    char *host = strtok(NULL, "/");
    if (host == NULL) {
        return 0;
    }

    return 1;
}

char *sanitize_url(char *url) {
    char *sanitized_url = malloc(MAX_URL_LENGTH * sizeof(char));
    if (sanitized_url == NULL) {
        return NULL;
    }

    char *scheme = strtok(url, "://");
    if (scheme == NULL) {
        strcpy(sanitized_url, "http://");
    } else {
        strcpy(sanitized_url, scheme);
    }

    char *host = strtok(NULL, "/");
    if (host == NULL) {
        strcat(sanitized_url, "invalid-host");
    } else {
        strcat(sanitized_url, host);
    }

    return sanitized_url;
}