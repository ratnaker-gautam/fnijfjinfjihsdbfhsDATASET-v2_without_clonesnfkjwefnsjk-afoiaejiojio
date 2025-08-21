//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

void sanitize_user_input(char *buffer) {
    char *p = buffer;
    char *start = buffer;
    int len = 0;

    // Remove all leading and trailing whitespace
    while (*p && isspace(*p)) {
        p++;
    }

    // Remove all non-alphanumeric characters
    while (*p && !isalnum(*p)) {
        p++;
    }

    // Normalize uppercase letters to lowercase
    while (*p) {
        *p = tolower(*p);
    }

    // Remove all consecutive repeated characters
    while (start < p && *p) {
        int count = 1;
        char prev = *start;

        for (p++; *p && *p == prev; p++) {
            count++;
        }

        if (count > 1) {
            *start = '\0';
        } else {
            start = p;
        }
    }

    // Copy the sanitized input back to the original buffer
    strcpy(buffer, start);
}

int main() {
    char buffer[MAX_BUFFER_SIZE];

    printf("Enter a string: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    sanitize_user_input(buffer);

    printf("Sanitized string: %s", buffer);

    return 0;
}