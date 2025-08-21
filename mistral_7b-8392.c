//MISTRAL-7B DATASET v1.0 Category: URL Sanitizer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LEN 256

// Function to remove special characters from a string
void sanitize_string(char *str) {
    int i, j;
    for (i = 0, j = 0; str[i] != '\0'; i++) {
        if (isalnum(str[i]) || str[i] == '/' || str[i] == '?' || str[i] == '&' || str[i] == '#' || str[i] == '=' || str[i] == '+' || str[i] == '-' || str[i] == '_') {
            str[j] = str[i];
            j++;
        }
    }
    str[j] = '\0';
}

// Function to check if a given string is a valid medieval URL
bool is_valid_medieval_url(char *url) {
    int len = strlen(url);
    if (len < 1 || len > MAX_LEN) {
        return false;
    }
    if (url[len - 1] != '/') {
        url[len] = '/';
        url[len + 1] = '\0';
    }
    if (strncmp(url, "/castle/", 6) != 0) {
        return false;
    }
    int i;
    for (i = 6; url[i] != '\0'; i++) {
        if (!isalnum(url[i]) && url[i] != '/') {
            return false;
        }
    }
    return true;
}

int main() {
    char url[MAX_LEN];
    printf("Enter a medieval URL: ");
    fgets(url, MAX_LEN, stdin);
    // Remove newline character from fgets input
    url[strcspn(url, "\n")] = '\0';
    // Sanitize the input string
    sanitize_string(url);
    // Check if the URL is valid
    if (is_valid_medieval_url(url)) {
        printf("Valid medieval URL: %s\n", url);
    } else {
        printf("Invalid medieval URL: %s\n", url);
    }
    return 0;
}