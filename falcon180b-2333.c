//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 2048

/**
 * Checks if a character is valid for use in a URL.
 *
 * @param c The character to check.
 * @return True if the character is valid, false otherwise.
 */
int is_valid_url_char(char c) {
    if ((c >= 'a' && c <= 'z') ||
        (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') ||
        c == '-' ||
        c == '.' ||
        c == '_' ||
        c == '~' ||
        c == '!' ||
        c == '$' ||
        c == '&' ||
        c == '\'' ||
        c == '(' ||
        c == ')' ||
        c == '*' ||
        c == '+' ||
        c == ',' ||
        c == ';' ||
        c == '=' ||
        c == '?' ||
        c == '@' ||
        c == '[' ||
        c == '\\' ||
        c == ']' ||
        c == '^' ||
        c == '`' ||
        c == '{' ||
        c == '|' ||
        c == '}' ||
        c == '~') {
        return 1;
    }
    return 0;
}

/**
 * Sanitizes a URL by removing any invalid characters.
 *
 * @param url The URL to sanitize.
 * @return A sanitized version of the URL.
 */
char* sanitize_url(char* url) {
    int i, j;
    char* sanitized_url = malloc(MAX_URL_LENGTH);
    if (sanitized_url == NULL) {
        printf("Error: Failed to allocate memory for sanitized URL.\n");
        exit(1);
    }
    i = 0;
    j = 0;
    while (url[i]!= '\0') {
        if (is_valid_url_char(url[i])) {
            sanitized_url[j] = url[i];
            j++;
        }
        i++;
    }
    sanitized_url[j] = '\0';
    return sanitized_url;
}

int main() {
    char* url = "https://example.com/path/to/file?query=string#fragment";
    char* sanitized_url = sanitize_url(url);
    printf("Sanitized URL: %s\n", sanitized_url);
    free(sanitized_url);
    return 0;
}