//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LEN 1000

/**
 * Function to sanitize user input
 *
 * @param input The user input to sanitize
 * @param sanitized_input The sanitized user input
 * @param sanitized_len The length of the sanitized user input
 *
 * @return 0 on success, -1 on failure
 */
int sanitize_input(const char* input, char* sanitized_input, size_t* sanitized_len) {
    // Initialize sanitized_len to the length of the input
    if (*sanitized_len == 0) {
        *sanitized_len = strlen(input);
    }

    // Check if the input is too long
    if (*sanitized_len > MAX_INPUT_LEN) {
        fprintf(stderr, "Error: Input is too long (%zu characters)\n", *sanitized_len);
        return -1;
    }

    // Copy the input to the sanitized_input buffer, replacing any non-alphanumeric characters with underscores
    char* sanitized_ptr = sanitized_input;
    const char* input_ptr = input;
    while (*input_ptr!= '\0') {
        if (isalnum(*input_ptr)) {
            *sanitized_ptr = *input_ptr;
            sanitized_ptr++;
        } else {
            *sanitized_ptr = '_';
            sanitized_ptr++;
        }
        input_ptr++;
    }

    // Set the terminating null character
    *sanitized_ptr = '\0';

    return 0;
}

int main() {
    char input[MAX_INPUT_LEN];
    char sanitized_input[MAX_INPUT_LEN];
    size_t sanitized_len = 0;

    // Get user input
    printf("Enter some text: ");
    fgets(input, MAX_INPUT_LEN, stdin);

    // Sanitize the input
    int result = sanitize_input(input, sanitized_input, &sanitized_len);
    if (result == 0) {
        printf("Sanitized input: %s\n", sanitized_input);
    } else {
        fprintf(stderr, "Error: %s\n", strerror(-result));
        return 1;
    }

    return 0;
}