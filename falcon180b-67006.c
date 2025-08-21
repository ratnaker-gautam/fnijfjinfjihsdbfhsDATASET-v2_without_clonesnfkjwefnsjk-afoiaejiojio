//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 2048

/*
 * Function to sanitize a URL by removing any illegal characters
 * and ensuring that the URL is properly formatted.
 *
 * @param url The URL to sanitize.
 * @param sanitized_url The sanitized URL.
 * @return 0 on success, -1 on failure.
 */
int sanitize_url(const char *url, char *sanitized_url) {
    int i, j, len;
    char *p;
    const char *allowed_chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;=%";

    /* Check if the URL is valid */
    if (strlen(url) >= MAX_URL_LENGTH) {
        fprintf(stderr, "Error: URL is too long.\n");
        return -1;
    }

    /* Copy the URL to the sanitized URL buffer */
    len = strlen(url);
    strcpy(sanitized_url, url);

    /* Replace any illegal characters with their URL-encoded equivalents */
    p = sanitized_url;
    while ((p = strpbrk(p, "!\"#$%&'()*+,./:;<=>?@[\\]^`{|}~"))!= NULL) {
        *p = '%';
        p += 2;
    }

    /* Check if the sanitized URL is valid */
    for (i = 0; i < len; i++) {
        if (strchr(allowed_chars, sanitized_url[i]) == NULL) {
            fprintf(stderr, "Error: Invalid character found in URL.\n");
            return -1;
        }
    }

    /* Add the protocol prefix if it is missing */
    if (strncmp(sanitized_url, "http://", 7)!= 0 &&
        strncmp(sanitized_url, "https://", 8)!= 0) {
        strcpy(sanitized_url, "http://");
        strcat(sanitized_url, sanitized_url);
    }

    return 0;
}

int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    fgets(url, MAX_URL_LENGTH, stdin);
    url[strcspn(url, "\n")] = '\0'; /* Remove the newline character */

    if (sanitize_url(url, sanitized_url) == 0) {
        printf("Sanitized URL: %s\n", sanitized_url);
    }

    return 0;
}