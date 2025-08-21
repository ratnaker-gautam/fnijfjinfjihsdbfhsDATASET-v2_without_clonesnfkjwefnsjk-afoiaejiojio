//MISTRAL-7B DATASET v1.0 Category: URL Sanitizer ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_DEPTH 10
#define BUF_SIZE 256

void sanitize_url(char *url, int depth) {
    char *token;
    int len = strlen(url);

    // Base case: if depth exceeds limit or URL is empty, return
    if (depth >= MAX_DEPTH || len <= 0) {
        printf("Sanitized URL (depth %d): %s\n", depth, url);
        return;
    }

    // Tokenize the URL using '?' as delimiter
    token = strchr(url, '?');

    // If '?' is not found, sanitize the whole URL
    if (token == NULL) {
        for (int i = 0; i < len; i++) {
            if (isalnum(url[i]) || url[i] == '.' || url[i] == '/')
                putchar(url[i]);
            else
                putchar('_');
        }
        putchar('\n');
        sanitize_url(url, depth + 1);
        return;
    }

    // Sanitize the part before '?'
    for (int i = 0; i < token - url; i++) {
        if (isalnum(url[i]) || url[i] == '.' || url[i] == '/')
            putchar(url[i]);
        else
            putchar('_');
    }

    // Print the '?' character
    putchar('?');

    // Recursively sanitize the query string
    for (int i = 0; i < (token + 1) - url; i++) {
        if ((token[i] == '&') || (token[i] == '=')) {
            putchar('_');
            i++;
        }
        if (isalnum(token[i]) || token[i] == '.' || token[i] == '/')
            putchar(token[i]);
        else
            putchar('_');
    }

    putchar('\n');
    sanitize_url(url + (token - url + 1), depth + 1);
}

int main() {
    char test_url[BUF_SIZE] = "http://example.com/path/to/file.html?param1=value1&param2=value2";

    sanitize_url(test_url, 0);
    return 0;
}