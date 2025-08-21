//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024

/*
 * Function to sanitize user input by removing any non-alphanumeric characters
 * and converting all characters to lowercase.
 * 
 * @param input The input string to sanitize
 * @param output The output string after sanitization
 * @param size The size of the output buffer
 * 
 * @return The length of the sanitized string, or -1 if an error occurred.
 */
int sanitize_input(const char* input, char* output, size_t size) {
    int len = 0;
    char* in_ptr = (char*)input;
    char* out_ptr = output;

    /* Remove non-alphanumeric characters */
    while (*in_ptr!= '\0') {
        if (isalnum(*in_ptr)) {
            /* Convert to lowercase */
            *out_ptr = tolower(*in_ptr);
            out_ptr++;
            len++;
        }
        in_ptr++;
    }

    /* Add null terminator */
    *out_ptr = '\0';

    /* Check for buffer overflow */
    if (len >= size) {
        printf("Error: Input string is too long.\n");
        return -1;
    }

    return len;
}

int main() {
    char input[MAX_INPUT_SIZE];
    char sanitized_input[MAX_INPUT_SIZE];

    /* Prompt user for input */
    printf("Enter a string: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    /* Sanitize input */
    int sanitized_len = sanitize_input(input, sanitized_input, MAX_INPUT_SIZE);

    /* Output sanitized string */
    if (sanitized_len >= 0) {
        printf("Sanitized input: %s\n", sanitized_input);
    }

    return 0;
}