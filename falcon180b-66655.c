//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

void sanitize_url(char *url) {
    int i, j;
    char *scheme = "http://";
    char *host;
    char *path;
    char *query;

    // Remove leading and trailing whitespace
    url[strcspn(url, "\n")] = '\0';
    url[strcspn(url, "\r")] = '\0';

    // Find the beginning of the hostname
    host = strchr(url, ':');
    if (host == NULL)
        host = strchr(url, '/');
    if (host == NULL)
        host = strchr(url, '?');
    if (host == NULL)
        host = strchr(url, '#');

    // Check if the URL is valid
    if (host == NULL || host >= url + strlen(url) - 1) {
        printf("Invalid URL: %s\n", url);
        return;
    }

    // Extract the scheme
    if (strncmp(url, "http://", 7) == 0) {
        scheme = "http://";
    } else if (strncmp(url, "https://", 8) == 0) {
        scheme = "https://";
    } else {
        printf("Invalid URL: %s\n", url);
        return;
    }

    // Extract the hostname
    host += strspn(host, ":/?#");
    path = strchr(host, '?');
    if (path!= NULL) {
        *path = '\0';
        query = path + 1;
    } else {
        query = "";
    }

    // Sanitize the hostname
    for (i = 0; host[i]!= '\0'; i++) {
        if (!isalnum(host[i]) && host[i]!= '.' && host[i]!= '-') {
            host[i] = '_';
        }
    }

    // Rebuild the URL
    sprintf(url, "%s%s%s%s", scheme, host, path, query);
}

int main() {
    char url[MAX_URL_LENGTH];

    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}