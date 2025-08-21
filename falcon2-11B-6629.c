//Falcon2-11B DATASET v1.0 Category: URL Sanitizer ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_URL_LENGTH 1000

void sanitize_url(char *url) {
    char *token;
    int i;
    char c;
    char *p = (char *)malloc(MAX_URL_LENGTH * sizeof(char));

    // Check for empty string
    if (strlen(url) == 0) {
        free(p);
        return;
    }

    // Convert the string to lowercase
    for (i = 0; i < strlen(url); i++) {
        c = url[i];
        p[i] = (c >= 'A' && c <= 'Z')? c + 32 : c;
    }

    // Check for invalid characters
    token = strtok(p, " ");
    while (token!= NULL) {
        if (token[0] == '(' || token[0] == ')' || token[0] == '{' || token[0] == '}' || token[0] == '[' || token[0] == ']') {
            printf("Invalid character detected: %c\n", token[0]);
            free(p);
            return;
        }
        token = strtok(NULL, " ");
    }

    // Check for too long URL
    if (strlen(p) > MAX_URL_LENGTH) {
        printf("URL is too long\n");
        free(p);
        return;
    }

    // Print sanitized URL
    printf("Sanitized URL: %s\n", p);
}

int main() {
    char url[] = "http://www.example.com/?q=123&p=456";
    sanitize_url(url);
    return 0;
}