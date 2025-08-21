//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

/*
 * Function to check if a character is valid in a URL
 * Returns 1 if valid, 0 otherwise
 */
int is_valid_url_char(char c) {
    if (isalnum(c) || c == '-' || c == '.' || c == '_' || c == '~' || c == '/' || c == '?'|| c == '&' || c == '=' || c == '+' || c == '%') {
        return 1;
    } else {
        return 0;
    }
}

/*
 * Function to sanitize a URL by removing any invalid characters
 * Returns a pointer to the sanitized URL, or NULL if the input URL is empty or too long
 */
char *sanitize_url(char *url) {
    char *sanitized_url = NULL;
    int sanitized_url_length = 0;

    /* Check for empty input */
    if (url == NULL || strlen(url) == 0) {
        return NULL;
    }

    /* Check for input that is too long */
    if (strlen(url) >= MAX_URL_LENGTH) {
        return NULL;
    }

    /* Allocate memory for the sanitized URL */
    sanitized_url = malloc(MAX_URL_LENGTH);
    if (sanitized_url == NULL) {
        return NULL;
    }

    /* Copy valid characters from the input URL to the sanitized URL */
    for (int i = 0; i < strlen(url); i++) {
        if (is_valid_url_char(url[i])) {
            sanitized_url[sanitized_url_length++] = url[i];
        }
    }

    /* Add a null terminator to the sanitized URL */
    sanitized_url[sanitized_url_length] = '\0';

    return sanitized_url;
}

int main() {
    char *input_url = "http://example.com/path?query=string&param=value#fragment";
    char *sanitized_url = sanitize_url(input_url);

    if (sanitized_url!= NULL) {
        printf("Sanitized URL: %s\n", sanitized_url);
        free(sanitized_url);
    } else {
        printf("Error sanitizing URL.\n");
    }

    return 0;
}