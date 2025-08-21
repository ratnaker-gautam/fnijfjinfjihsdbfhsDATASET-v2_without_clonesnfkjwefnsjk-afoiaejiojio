//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 100
#define INVALID_CHARACTERS "\"'`~!@#$%^&*()_+-=[]{}\\|;':\",./<>?"

int is_valid_input(char *input) {
    int i;

    for (i = 0; input[i]!= '\0'; i++) {
        if (strchr(INVALID_CHARACTERS, input[i])!= NULL) {
            return 0;
        }
    }

    return 1;
}

void sanitize_input(char *input) {
    int i, j;
    char sanitized_input[MAX_INPUT_LENGTH];
    int sanitized_input_length = 0;

    for (i = 0; input[i]!= '\0'; i++) {
        if (strchr(INVALID_CHARACTERS, input[i]) == NULL) {
            sanitized_input[sanitized_input_length++] = input[i];
        }
    }

    sanitized_input[sanitized_input_length] = '\0';

    for (i = 0, j = strlen(sanitized_input) - 1; i < j; i++, j--) {
        char temp = sanitized_input[i];
        sanitized_input[i] = sanitized_input[j];
        sanitized_input[j] = temp;
    }

    strcpy(input, sanitized_input);
}

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Enter some input: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    if (is_valid_input(input)) {
        printf("Input is valid.\n");
    } else {
        printf("Input contains invalid characters.\n");
        sanitize_input(input);
        printf("Sanitized input: %s\n", input);
    }

    return 0;
}