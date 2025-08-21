//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048
#define MAX_ALLOWED_SCHEMES 10

char *allowed_schemes[MAX_ALLOWED_SCHEMES] = {"http", "https", "ftp", "ftps", "sftp", "smb", "smb2", "smb3", "webdav", "dav"};

bool is_allowed_scheme(char *scheme) {
    int i;
    for (i = 0; i < MAX_ALLOWED_SCHEMES; i++) {
        if (strcmp(scheme, allowed_schemes[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool is_valid_url(char *url) {
    if (strlen(url) > MAX_URL_LENGTH) {
        return false;
    }

    char *scheme = strtok(url, ":");
    if (scheme == NULL ||!is_allowed_scheme(scheme)) {
        return false;
    }

    char *host = strtok(NULL, ":");
    if (host == NULL) {
        return false;
    }

    char *port = strtok(NULL, ":");
    if (port == NULL) {
        return false;
    } else if (strlen(port) > 5) {
        return false;
    }

    char *path = strtok(NULL, ":");
    if (path == NULL) {
        return false;
    }

    return true;
}

void sanitize_url(char *url) {
    if (!is_valid_url(url)) {
        printf("Invalid URL: %s\n", url);
        return;
    }

    char *scheme = strtok(url, ":");
    char *host = strtok(NULL, ":");
    char *port = strtok(NULL, ":");
    char *path = strtok(NULL, ":");

    printf("Sanitized URL: %s://%s:%s%s\n", scheme, host, port, path);
}

int main() {
    char url[MAX_URL_LENGTH];
    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);

    sanitize_url(url);

    return 0;
}