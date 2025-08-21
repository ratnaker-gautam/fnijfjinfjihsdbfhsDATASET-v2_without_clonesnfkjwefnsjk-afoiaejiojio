//Code Llama-13B DATASET v1.0 Category: URL Sanitizer ; Style: puzzling
#include <stdio.h>
#include <string.h>

#define MAX_URL_LEN 256
#define MAX_SANITIZED_URL_LEN 512

void sanitize_url(char *url) {
    int i, j;
    char sanitized_url[MAX_SANITIZED_URL_LEN];
    char *ptr = url;

    // Remove whitespace
    while (*ptr == ' ') {
        ptr++;
    }

    // Remove trailing whitespace
    for (i = strlen(url) - 1; i >= 0; i--) {
        if (url[i] == ' ') {
            url[i] = '\0';
        } else {
            break;
        }
    }

    // Remove non-alphanumeric characters
    for (i = 0, j = 0; url[i] != '\0'; i++) {
        if (isalnum(url[i])) {
            sanitized_url[j++] = url[i];
        }
    }
    sanitized_url[j] = '\0';

    // Replace spaces with underscores
    for (i = 0; i < strlen(sanitized_url); i++) {
        if (sanitized_url[i] == ' ') {
            sanitized_url[i] = '_';
        }
    }

    // Truncate if too long
    if (strlen(sanitized_url) > MAX_SANITIZED_URL_LEN - 1) {
        sanitized_url[MAX_SANITIZED_URL_LEN - 1] = '\0';
    }

    // Print sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    char url[MAX_URL_LEN];
    printf("Enter URL: ");
    fgets(url, MAX_URL_LEN, stdin);
    sanitize_url(url);
    return 0;
}