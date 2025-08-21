//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 2048

/*
 * Returns true if the given character is a valid URL character, false otherwise.
 */
static int is_valid_url_char(char c) {
    if (isalnum(c)) {
        return 1;
    }

    switch (c) {
        case '-':
        case '_':
        case '.':
        case '~':
            return 1;
        default:
            return 0;
    }
}

/*
 * Sanitizes the given URL by removing any invalid characters and returning the
 * sanitized URL. The sanitized URL is guaranteed to be no longer than MAX_URL_LEN.
 */
char* sanitize_url(const char* url) {
    size_t len = strlen(url);
    if (len >= MAX_URL_LEN) {
        return NULL;
    }

    char* sanitized_url = malloc(len + 1);
    if (sanitized_url == NULL) {
        return NULL;
    }

    size_t sanitized_len = 0;
    for (size_t i = 0; i < len; i++) {
        char c = url[i];
        if (is_valid_url_char(c)) {
            sanitized_url[sanitized_len++] = c;
        }
    }
    sanitized_url[sanitized_len] = '\0';

    return sanitized_url;
}

int main() {
    char* unsanitized_url = "https://example.com/path?query=string#fragment";
    char* sanitized_url = sanitize_url(unsanitized_url);

    if (sanitized_url == NULL) {
        printf("Error: URL is too long or contains invalid characters.\n");
    } else {
        printf("Sanitized URL: %s\n", sanitized_url);
        free(sanitized_url);
    }

    return 0;
}