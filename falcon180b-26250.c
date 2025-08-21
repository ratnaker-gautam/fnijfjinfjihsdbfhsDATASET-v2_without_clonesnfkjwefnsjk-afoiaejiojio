//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_INPUT_LENGTH 1024

int main() {
    char input_buffer[MAX_INPUT_LENGTH];
    char sanitized_buffer[MAX_INPUT_LENGTH];
    int sanitized_buffer_index = 0;
    int input_buffer_index = 0;
    int is_input_complete = 0;
    int is_sanitized_buffer_full = 0;

    printf("Enter input to sanitize:\n");

    while (!is_input_complete) {
        if (input_buffer_index >= MAX_INPUT_LENGTH) {
            printf("Input too long. Please enter a shorter input.\n");
            exit(1);
        }

        char c = getchar();
        if (c == EOF) {
            is_input_complete = 1;
        } else if (c == '\n') {
            input_buffer[input_buffer_index] = '\0';
            is_input_complete = 1;
        } else if (isprint(c)) {
            input_buffer[input_buffer_index++] = c;
        } else {
            printf("Invalid input character. Please enter a valid input.\n");
            exit(1);
        }
    }

    printf("Sanitizing input...\n");

    while (!is_sanitized_buffer_full) {
        if (sanitized_buffer_index >= MAX_INPUT_LENGTH) {
            printf("Sanitized input too long. Please enter a shorter input.\n");
            exit(1);
        }

        char c = input_buffer[input_buffer_index];
        if (isprint(c)) {
            sanitized_buffer[sanitized_buffer_index++] = c;
        } else {
            printf("Invalid input character. Please enter a valid input.\n");
            exit(1);
        }
        input_buffer_index++;
    }

    printf("Sanitized input: %s\n", sanitized_buffer);

    return 0;
}