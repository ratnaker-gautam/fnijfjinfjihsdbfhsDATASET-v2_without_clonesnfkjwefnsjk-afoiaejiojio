//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100
#define MAX_CHAR 255

void sanitize_input(char *input, int *length) {
    int i = 0, j = 0;
    while (i < *length && j < MAX_INPUT_LENGTH) {
        char c = input[i];
        if (c >= 'A' && c <= 'Z') {
            input[j++] = c;
            i++;
        } else if (c >= 'a' && c <= 'z') {
            input[j++] = c;
            i++;
        } else if (c >= '0' && c <= '9') {
            input[j++] = c;
            i++;
        } else if (c == ' ' || c == '\t') {
            input[j++] = ' ';
            i++;
        } else if (c == '\n') {
            input[j] = '\0';
            *length = j;
            return;
        } else {
            i++;
        }
    }
    input[j] = '\0';
    *length = j;
}

int main() {
    char input[MAX_INPUT_LENGTH];
    int length = 0;
    char c;

    printf("Enter a string: ");
    while ((c = getchar()) != '\n') {
        if (c < 0) {
            printf("Error reading input\n");
            return 1;
        }
        putchar(c);
        input[length++] = c;
    }
    input[length] = '\0';

    sanitize_input(input, &length);

    printf("Sanitized string: %s\n", input);
    printf("String length: %d\n", length);

    return 0;
}