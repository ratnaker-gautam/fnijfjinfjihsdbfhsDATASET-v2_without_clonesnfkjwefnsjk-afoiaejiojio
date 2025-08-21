//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 4096

/**
 * Sanitizes a URL by removing any non-alphanumeric characters,
 * converting all characters to lowercase, and adding "http://" if
 * the URL does not already start with it.
 *
 * @param url The URL to sanitize.
 * @param sanitized_url A buffer to store the sanitized URL.
 * @param sanitized_url_length The length of the sanitized_url buffer.
 * @return 1 if the URL was sanitized successfully, 0 otherwise.
 */
int sanitize_url(const char *url, char *sanitized_url, size_t sanitized_url_length) {
    char *p = sanitized_url;
    const char *q = url;
    size_t n = 0;

    /* Remove any leading "http://" */
    while (*q == 'h' && n < sanitized_url_length - 7) {
        if (strncasecmp(q, "http://", 7) == 0) {
            q += 7;
        } else {
            break;
        }
        n++;
    }

    /* Copy the remaining characters and sanitize them */
    while (*q && n < sanitized_url_length - 1) {
        if (isalnum(*q)) {
            *p++ = tolower(*q);
            n++;
        }
        q++;
    }

    /* Add "http://" if it was removed earlier */
    if (n == 0 || strncasecmp(sanitized_url, "http://", 7)!= 0) {
        strncpy(sanitized_url, "http://", sanitized_url_length - n);
        p = sanitized_url + 7;
        n = 7;
    }

    /* Terminate the string */
    *p = '\0';

    return n > 0 && n <= sanitized_url_length - 1;
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    fgets(input_url, MAX_URL_LENGTH, stdin);

    if (sanitize_url(input_url, sanitized_url, MAX_URL_LENGTH)) {
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        printf("Error: Input URL is too long or contains invalid characters.\n");
    }

    return 0;
}