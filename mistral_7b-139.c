//MISTRAL-7B DATASET v1.0 Category: URL Sanitizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 1024
#define ALLOWED_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-_/"

typedef struct {
    bool is_valid;
    char output[MAX_INPUT_LENGTH];
} sanitized_url;

void sanitize_url(char *input, sanitized_url *output) {
    int i, j;
    int input_length = strlen(input);
    int output_index = 0;

    output->is_valid = true;

    for (i = 0; i < input_length && output_index < MAX_INPUT_LENGTH; i++) {
        if (strchr(ALLOWED_CHARS, input[i]) == NULL) {
            output->is_valid = false;
            break;
        }
        output->output[output_index++] = input[i];
    }

    if (!output->is_valid) {
        output->output[0] = '\0';
        return;
    }

    for (i = 0, j = output_index - 1; i < output_index && j >= 0; i++, j--) {
        if (input[i] == '/' && output->output[i] != '/') {
            output->output[j + 1] = '/';
            output_index++;
        }
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    sanitized_url output;

    printf("Enter a URL: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    sanitize_url(input, &output);

    if (output.is_valid) {
        printf("Sanitized URL: %s\n", output.output);
    } else {
        printf("Invalid URL\n");
    }

    return 0;
}