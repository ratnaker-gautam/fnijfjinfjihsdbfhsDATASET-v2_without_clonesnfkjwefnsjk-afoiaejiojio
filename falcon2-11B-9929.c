//Falcon2-11B DATASET v1.0 Category: URL Sanitizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 100
#define MAX_DOMAIN_LENGTH 100

void sanitize_url(char* url) {
    char domain[MAX_DOMAIN_LENGTH];
    char query[MAX_URL_LENGTH];
    char path[MAX_URL_LENGTH];
    char fragment[MAX_URL_LENGTH];

    int domain_len = 0;
    int query_len = 0;
    int path_len = 0;
    int fragment_len = 0;

    int i = 0;
    int j = 0;

    while (url[i]!= '\0') {
        if (url[i] == '/') {
            break;
        }
        i++;
    }

    if (i == 0) {
        printf("Invalid URL.\n");
        return;
    }

    while (url[i]!= '/') {
        if (url[i] == '?') {
            break;
        }
        i++;
    }

    if (i == 0) {
        printf("Invalid URL.\n");
        return;
    }

    while (url[i]!= '\0') {
        if (url[i] == '?') {
            break;
        }
        i++;
    }

    if (i == 0) {
        printf("Invalid URL.\n");
        return;
    }

    while (url[i]!= '\0') {
        if (url[i] == '#') {
            break;
        }
        i++;
    }

    if (i == 0) {
        printf("Invalid URL.\n");
        return;
    }

    while (url[i]!= '\0') {
        if (url[i] == '#') {
            break;
        }
        i++;
    }

    strcpy(domain, url);
    strcpy(query, url + 1);
    strcpy(path, url + domain_len + 1);
    strcpy(fragment, url + domain_len + query_len + 1);

    domain_len = strlen(domain);
    query_len = strlen(query);
    path_len = strlen(path);
    fragment_len = strlen(fragment);

    printf("Domain: %s\nQuery: %s\nPath: %s\nFragment: %s\n", domain, query, path, fragment);
}

int main() {
    char url[MAX_URL_LENGTH];

    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);

    sanitize_url(url);

    return 0;
}