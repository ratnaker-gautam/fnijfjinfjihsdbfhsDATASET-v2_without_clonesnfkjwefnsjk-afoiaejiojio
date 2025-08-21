//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == '!' || c == '$' || c == '&' || c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' || c == ',' || c == ';' || c == '=' || c == ':' || c == '@' || c == '?' || c == '/' || c == '\\' || c == '|' || c == '^' || c == '`' || c == '{' || c == '}' || c == '~') {
        return 1;
    }
    return 0;
}

// Function to check if a string is a valid URL
int is_valid_url(char* url) {
    int i = 0;
    while (url[i]!= '\0') {
        if (!is_valid_url_char(url[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to sanitize a URL
char* sanitize_url(char* url) {
    int i = 0;
    int j = 0;
    char sanitized_url[MAX_URL_LENGTH];
    while (url[i]!= '\0') {
        if (is_valid_url_char(url[i])) {
            sanitized_url[j] = tolower(url[i]);
            i++;
            j++;
        }
    }
    sanitized_url[j] = '\0';
    return strdup(sanitized_url);
}

int main() {
    char url[MAX_URL_LENGTH] = "http://example.com/path/to/file.html?query=string#fragment";
    char* sanitized_url = sanitize_url(url);
    printf("Sanitized URL: %s\n", sanitized_url);
    free(sanitized_url);
    return 0;
}