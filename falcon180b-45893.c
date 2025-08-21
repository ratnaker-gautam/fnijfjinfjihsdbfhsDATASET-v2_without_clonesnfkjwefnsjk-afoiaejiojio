//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_URL_LENGTH 4096
#define ALLOWED_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;=%"

int is_allowed_character(char c) {
    char* allowed_chars = ALLOWED_CHARACTERS;
    while(*allowed_chars) {
        if(c == *allowed_chars) {
            return 1;
        }
        allowed_chars++;
    }
    return 0;
}

void sanitize_url(char* url) {
    int length = strlen(url);
    if(length > MAX_URL_LENGTH) {
        printf("Error: URL is too long\n");
        exit(1);
    }
    char* sanitized_url = malloc(length + 1);
    if(!sanitized_url) {
        printf("Error: Memory allocation failed\n");
        exit(1);
    }
    int sanitized_length = 0;
    char* current_sanitized_char = sanitized_url;
    while(*url) {
        if(is_allowed_character(*url)) {
            *current_sanitized_char = *url;
            current_sanitized_char++;
            sanitized_length++;
        }
        url++;
    }
    *current_sanitized_char = '\0';
    printf("Sanitized URL: %s\n", sanitized_url);
    free(sanitized_url);
}

int main() {
    char* url = "https://www.example.com/path/to/resource?query=string#fragment";
    sanitize_url(url);
    return 0;
}