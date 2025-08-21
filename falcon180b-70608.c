//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

/* Function to sanitize user input */
void sanitize_input(char *input) {
    int i, j;
    char sanitized_input[MAX_LINE_LENGTH];
    sanitized_input[0] = '\0';

    /* Remove leading/trailing whitespace */
    for (i = 0; i < strlen(input); i++) {
        if (!isspace(input[i])) {
            strncat(sanitized_input, input + i, strlen(input) - i);
            break;
        }
    }

    /* Convert to uppercase */
    for (i = 0; i < strlen(sanitized_input); i++) {
        sanitized_input[i] = toupper(sanitized_input[i]);
    }

    /* Remove non-alphabetic characters */
    for (i = 0; i < strlen(sanitized_input); i++) {
        if (!isalpha(sanitized_input[i])) {
            for (j = i; j < strlen(sanitized_input) - 1; j++) {
                sanitized_input[j] = sanitized_input[j + 1];
            }
            sanitized_input[strlen(sanitized_input) - 1] = '\0';
            i--;
        }
    }

    /* Copy sanitized input back to original string */
    strcpy(input, sanitized_input);
}

int main() {
    char input[MAX_LINE_LENGTH];
    printf("Enter thy name, fair maiden:\n");
    fgets(input, MAX_LINE_LENGTH, stdin);

    sanitize_input(input);

    printf("Hark! Thou art known as %s\n", input);

    return 0;
}