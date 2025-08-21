//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void sanitize_input(char *input) {
    int i, j;
    char tmp[MAX_LENGTH];
    strcpy(tmp, input);

    // Remove leading/trailing whitespace
    for (i = 0; i < strlen(tmp); i++) {
        if (isspace(tmp[i])) {
            tmp[i] = '\0';
        }
    }

    // Remove consecutive whitespace
    j = 0;
    for (i = 0; i < strlen(tmp); i++) {
        if (!isspace(tmp[i])) {
            tmp[j++] = tmp[i];
        }
    }
    tmp[j] = '\0';

    // Remove special characters
    for (i = 0; i < strlen(tmp); i++) {
        if (!isalnum(tmp[i])) {
            tmp[i] = '\0';
        }
    }

    // Copy sanitized input back
    strcpy(input, tmp);
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter some text to sanitize:\n");
    fgets(input, MAX_LENGTH, stdin);

    sanitize_input(input);

    printf("Sanitized input: %s\n", input);

    return 0;
}