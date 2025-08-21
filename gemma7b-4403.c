//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 255

void sanitize_user_input(char *input) {
    char *ptr = input;
    char *start = input;
    int length = 0;

    // Strip leading and trailing whitespace
    while (*ptr && isspace(*ptr)) {
        ptr++;
    }

    // Remove non-ASCII characters
    while (*ptr) {
        if (!isascii(*ptr)) {
            *ptr = '\0';
        } else {
            ptr++;
        }
    }

    // Normalize case
    while (*start) {
        *start = tolower(*start);
    }

    // Trim trailing whitespace
    while (*ptr && isspace(*ptr)) {
        *ptr = '\0';
    }

    // Return the sanitized input
    return;
}

int main() {
    char name[MAX_NAME_LENGTH];

    printf("Enter your name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);

    sanitize_user_input(name);

    printf("Welcome, %s!\n", name);

    return 0;
}