//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

// Function to check if a URL is valid
int is_valid_url(char *url) {
    // Regex pattern for a valid URL
    char *pattern = "^((https?|ftp)://|(www|ftp)\\.)?[a-z0-9-]+(\\.[a-z0-9-]+)+([/?].*)?$";

    // Compile the regex pattern
    regex_t regex;
    int reti = regcomp(&regex, pattern, REG_EXTENDED);
    if (reti) {
        fprintf(stderr, "Could not compile regex: %s\n", strerror(reti));
        return 0;
    }

    // Execute the regex on the URL
    reti = regexec(&regex, url, 0, NULL, 0);
    if (reti == REG_NOMATCH) {
        regfree(&regex);
        return 0;
    }

    // Free the regex
    regfree(&regex);

    // The URL is valid
    return 1;
}

// Function to sanitize a URL
char *sanitize_url(char *url) {
    // Allocate memory for the sanitized URL
    char *sanitized_url = malloc(strlen(url) + 1);
    if (!sanitized_url) {
        fprintf(stderr, "Could not allocate memory for sanitized URL\n");
        return NULL;
    }

    // Copy the URL into the sanitized URL
    strcpy(sanitized_url, url);

    // Remove any leading or trailing whitespace
    while (*sanitized_url == ' ') {
        sanitized_url++;
    }
    while (*sanitized_url != '\0' && sanitized_url[strlen(sanitized_url) - 1] == ' ') {
        sanitized_url[strlen(sanitized_url) - 1] = '\0';
    }

    // Remove any invalid characters
    for (int i = 0; i < strlen(sanitized_url); i++) {
        if (!isalnum(sanitized_url[i]) && sanitized_url[i] != '.' && sanitized_url[i] != '-' && sanitized_url[i] != '_' && sanitized_url[i] != '/' && sanitized_url[i] != ':' && sanitized_url[i] != '?' && sanitized_url[i] != '&' && sanitized_url[i] != '=') {
            sanitized_url[i] = '_';
        }
    }

    // Return the sanitized URL
    return sanitized_url;
}

int main() {
    // The URL to be sanitized
    char *url = "http://www.example.com/path/to/file.html?query=string#fragment";

    // Check if the URL is valid
    if (!is_valid_url(url)) {
        fprintf(stderr, "The URL is not valid\n");
        return 1;
    }

    // Sanitize the URL
    char *sanitized_url = sanitize_url(url);
    if (!sanitized_url) {
        fprintf(stderr, "Could not sanitize the URL\n");
        return 1;
    }

    // Print the sanitized URL
    printf("The sanitized URL is: %s\n", sanitized_url);

    // Free the sanitized URL
    free(sanitized_url);

    return 0;
}