//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1000

int main() {
    char input[MAX_INPUT_LENGTH];
    int input_length;
    int i;

    printf("Enter a string: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input_length = strlen(input);

    // Remove leading and trailing whitespace
    for (i = 0; i < input_length; i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
            input_length--;
        }
    }

    // Remove consecutive whitespace
    for (i = 0; i < input_length; i++) {
        if (isspace(input[i])) {
            int j;
            for (j = i + 1; j < input_length; j++) {
                if (!isspace(input[j])) {
                    strcpy(input + i, input + j);
                    input_length--;
                    break;
                }
            }
        }
    }

    // Remove non-alphanumeric characters
    for (i = 0; i < input_length; i++) {
        if (!isalnum(input[i])) {
            input[i] = '\0';
            input_length--;
        }
    }

    // Remove leading and trailing whitespace again
    for (i = 0; i < input_length; i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
            input_length--;
        }
    }

    printf("Sanitized input: %s\n", input);

    return 0;
}