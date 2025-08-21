//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <regex.h>

#define MAX_URL_LENGTH 2048

int is_valid_url(const char *url);
void sanitize_url(char *url);

int main() {
    char url[MAX_URL_LENGTH];
    printf("Enter a URL to sanitize: ");
    fgets(url, MAX_URL_LENGTH, stdin);
    if (is_valid_url(url)) {
        sanitize_url(url);
        printf("Sanitized URL: %s\n", url);
    } else {
        printf("Invalid URL.\n");
    }
    return 0;
}

int is_valid_url(const char *url) {
    regex_t regex;
    regmatch_t matches[10];
    char pattern[] = "^https?://([\\w-]+\\.)+[\\w-]+(/[\\w- ;,@:/%=+&]*)?$";
    int ret = regcomp(&regex, pattern, REG_EXTENDED);
    if (ret!= 0) {
        printf("Error compiling regex: %s\n", strerror(ret));
        exit(1);
    }
    ret = regexec(&regex, url, 10, matches, 0);
    regfree(&regex);
    if (ret == 0 && matches[0].rm_so == 0 && matches[0].rm_eo == strlen(url) - 1) {
        return 1;
    }
    return 0;
}

void sanitize_url(char *url) {
    int i = 0, j = 0;
    char buffer[MAX_URL_LENGTH];
    while (url[i] && url[i]!= '?') {
        if (isalnum(url[i]) || url[i] == '-' || url[i] == '.' || url[i] == '_' || url[i] == '~' || url[i] == '+' || url[i] == '=' || url[i] == '%' || url[i] == '&') {
            buffer[j++] = url[i];
        }
        i++;
    }
    buffer[j] = '\0';
    strcpy(url, buffer);
}