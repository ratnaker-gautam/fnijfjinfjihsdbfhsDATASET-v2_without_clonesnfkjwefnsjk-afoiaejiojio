//Code Llama-13B DATASET v1.0 Category: User Input Sanitizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LEN 100

void sanitize_input(char* input) {
    // Remove any leading or trailing whitespace
    trim_whitespace(input);

    // Replace any non-alphanumeric characters with '_'
    char* p = input;
    while (*p) {
        if (!isalnum(*p)) {
            *p = '_';
        }
        p++;
    }

    // Make sure the input is not empty
    if (strlen(input) == 0) {
        printf("Error: Input cannot be empty\n");
        exit(1);
    }
}

void trim_whitespace(char* input) {
    char* start = input;
    char* end = input + strlen(input) - 1;

    // Trim leading whitespace
    while (isspace(*start)) {
        start++;
    }

    // Trim trailing whitespace
    while (isspace(*end)) {
        end--;
    }

    // Move the null terminator to the end of the trimmed string
    *(end + 1) = '\0';

    // Copy the trimmed string back to the original input
    strcpy(input, start);
}

int main() {
    char input[MAX_INPUT_LEN];
    printf("Enter input: ");
    fgets(input, MAX_INPUT_LEN, stdin);

    sanitize_input(input);

    printf("Sanitized input: %s\n", input);

    return 0;
}