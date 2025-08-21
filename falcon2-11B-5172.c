//Falcon2-11B DATASET v1.0 Category: URL Sanitizer ; Style: introspective
#include <stdio.h>
#include <string.h>

int is_safe_char(char c) {
    if (c >= 'a' && c <= 'z') {
        return 1;
    } else if (c >= 'A' && c <= 'Z') {
        return 1;
    } else if (c >= '0' && c <= '9') {
        return 1;
    } else if (c == '-') {
        return 1;
    } else if (c == '.') {
        return 1;
    } else if (c == '_') {
        return 1;
    } else if (c == '/') {
        return 1;
    } else if (c == '=') {
        return 1;
    } else if (c == '&') {
        return 1;
    } else if (c == '%') {
        return 1;
    } else if (c == '?') {
        return 1;
    } else if (c == '!') {
        return 1;
    } else if (c == '(') {
        return 1;
    } else if (c == ')') {
        return 1;
    } else if (c == '*') {
        return 1;
    } else if (c == '+') {
        return 1;
    } else if (c == ',') {
        return 1;
    } else if (c == ':') {
        return 1;
    } else if (c == ';') {
        return 1;
    } else if (c == '#') {
        return 1;
    } else if (c == '@') {
        return 1;
    } else if (c == '[') {
        return 1;
    } else if (c == ']') {
        return 1;
    } else if (c == '\\') {
        return 1;
    } else if (c == '^') {
        return 1;
    } else if (c == '{') {
        return 1;
    } else if (c == '}') {
        return 1;
    } else if (c == '|') {
        return 1;
    } else if (c == '<') {
        return 1;
    } else if (c == '>') {
        return 1;
    } else if (c == '~') {
        return 1;
    } else {
        return 0;
    }
}

int sanitize_url(char* url) {
    int length = strlen(url);
    for (int i = 0; i < length; i++) {
        if (!is_safe_char(url[i])) {
            printf("Invalid character at index %d: %c\n", i, url[i]);
            return 1;
        }
    }
    return 0;
}

int main() {
    char url[] = "https://www.example.com/?q=apple&page=1&sort=price+desc&limit=10&filter=color:red&format=json";
    if (sanitize_url(url)) {
        printf("URL is not sanitized\n");
    } else {
        printf("URL is sanitized\n");
    }
    return 0;
}