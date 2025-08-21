//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_INPUT_LENGTH 1024

int main(void) {
    char input[MAX_INPUT_LENGTH];
    int input_length;
    int i;
    char *sanitized_input;

    printf("Enter some input (up to %d characters): ", MAX_INPUT_LENGTH - 1);
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input_length = strlen(input);

    // Remove leading and trailing whitespace
    for (i = 0; i < input_length; i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
            input_length--;
        }
    }

    // Remove non-ASCII characters
    sanitized_input = malloc(input_length + 1);
    if (sanitized_input == NULL) {
        printf("Failed to allocate memory for sanitized input.\n");
        return 1;
    }
    i = 0;
    while (i < input_length) {
        if (input[i] >= 32 && input[i] <= 126) {
            sanitized_input[i] = input[i];
            i++;
        } else {
            sanitized_input[i] = '?';
            i++;
        }
    }
    sanitized_input[i] = '\0';

    // Output sanitized input
    printf("Sanitized input: %s\n", sanitized_input);

    free(sanitized_input);

    return 0;
}