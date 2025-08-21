//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define ALLOWED_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_"

typedef enum {
    SUCCESS,
    INVALID_LENGTH,
    INVALID_CHARACTERS
} SanitizationResult;

void trim_newline(char *str) {
    char *pos;
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}

SanitizationResult sanitize_input(const char *input, char *output, size_t output_size) {
    size_t length = strlen(input);
    
    // Check for maximum length
    if (length >= output_size) {
        return INVALID_LENGTH;
    }

    // Check and copy allowed characters
    for (size_t i = 0; i < length; i++) {
        if (strchr(ALLOWED_CHARACTERS, input[i]) != NULL) {
            output[i] = input[i];
        } else {
            return INVALID_CHARACTERS;
        }
    }

    // Null-terminate sanitized string
    output[length] = '\0';
    return SUCCESS;
}

void display_result(SanitizationResult result) {
    switch (result) {
        case SUCCESS:
            printf("Input sanitized successfully!\n");
            break;
        case INVALID_LENGTH:
            printf("Error: Input exceeds maximum allowed length.\n");
            break;
        case INVALID_CHARACTERS:
            printf("Error: Input contains invalid characters.\n");
            break;
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char sanitized_output[MAX_INPUT_SIZE];
    SanitizationResult result;

    printf("Enter your input (max 255 characters): ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        trim_newline(input);
        result = sanitize_input(input, sanitized_output, sizeof(sanitized_output));
        display_result(result);
        
        if (result == SUCCESS) {
            printf("Sanitized output: %s\n", sanitized_output);
        }
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}