//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 2048

typedef struct {
    char *url;
    int len;
} url_t;

url_t *url_sanitize(const char *input) {
    char *sanitized_url = NULL;
    int len = 0;
    url_t *result = NULL;

    sanitized_url = malloc(MAX_URL_LEN);
    if (sanitized_url == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        return NULL;
    }

    len = strlen(input);
    for (int i = 0; i < len; i++) {
        char c = tolower(input[i]);
        if (c >= 'a' && c <= 'z' || c >= '0' && c <= '9' || c == '-' || c == '.' || c == '_' || c == '~') {
            sanitized_url[i] = c;
        } else {
            sanitized_url[i] = '%';
            sprintf(&sanitized_url[i+1], "%02X", (unsigned char)c);
        }
    }
    sanitized_url[len] = '\0';

    result = malloc(sizeof(url_t));
    if (result == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        free(sanitized_url);
        return NULL;
    }

    result->url = sanitized_url;
    result->len = strlen(sanitized_url);

    return result;
}

void url_free(url_t *url) {
    free(url->url);
    free(url);
}

int main() {
    char *input = "https://www.example.com/path?query=string#fragment";
    url_t *sanitized_url = url_sanitize(input);
    if (sanitized_url == NULL) {
        return 1;
    }

    printf("Sanitized URL: %s\n", sanitized_url->url);
    url_free(sanitized_url);

    return 0;
}