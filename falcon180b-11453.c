//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_INPUT_LENGTH 1024
#define MAX_SANITIZED_LENGTH (MAX_INPUT_LENGTH * 2)

/*
 * Sanitize input by removing all non-printable characters and limiting the length.
 * Returns the sanitized string or NULL if input is empty or too long.
 */
char* sanitize_input(const char* input) {
    if (input == NULL || strlen(input) == 0) {
        return NULL;
    }

    char sanitized[MAX_SANITIZED_LENGTH] = { 0 };
    int sanitized_length = 0;

    for (int i = 0; i < strlen(input); i++) {
        if (isprint(input[i])) {
            sanitized[sanitized_length++] = input[i];
        }

        if (sanitized_length >= MAX_SANITIZED_LENGTH) {
            break;
        }
    }

    return strdup(sanitized);
}

int main() {
    char input[MAX_INPUT_LENGTH] = { 0 };

    printf("Enter some text to sanitize: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    char* sanitized_input = sanitize_input(input);

    if (sanitized_input!= NULL) {
        printf("Sanitized input: %s\n", sanitized_input);
    } else {
        printf("Input is too long or contains non-printable characters.\n");
    }

    free(sanitized_input);
    return 0;
}