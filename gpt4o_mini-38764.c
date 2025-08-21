//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define MAX_LOG_SIZE 1024

void sanitize_input(const char* input, char* sanitized_output);
void log_sanitized_input(const char* sanitized_input);
void display_log();
int is_valid_character(char c);

char log_buffer[MAX_LOG_SIZE] = {0};
size_t log_length = 0;

int main() {
    char input[MAX_INPUT_SIZE];
    char sanitized_output[MAX_INPUT_SIZE];

    printf("Welcome to the User Input Sanitizer!\n");
    printf("Enter your input (up to %d characters). Type 'exit' to quit.\n", MAX_INPUT_SIZE - 1);

    while (1) {
        printf("Input: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Handle EOF or error
        }

        // Remove the newline character if it exists
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }

        sanitize_input(input, sanitized_output);
        printf("Sanitized Output: %s\n", sanitized_output);
        
        log_sanitized_input(sanitized_output);
        printf("Sanitized input logged.\n");
        display_log();
    }

    printf("Exiting. Thank you for using the User Input Sanitizer!\n");
    return 0;
}

void sanitize_input(const char* input, char* sanitized_output) {
    size_t j = 0;
    for (size_t i = 0; i < strlen(input); i++) {
        char c = input[i];
        if (is_valid_character(c)) {
            sanitized_output[j++] = c;
        }
    }
    sanitized_output[j] = '\0'; // Null-terminate the sanitized string
}

int is_valid_character(char c) {
    // Allow only alphanumeric characters, spaces, and a few special chars
    return isalnum(c) || isspace(c) || c == '.' || c == ',' || c == '-' || c == '_';
}

void log_sanitized_input(const char* sanitized_input) {
    size_t length = strlen(sanitized_input);
    if (log_length + length + 1 >= MAX_LOG_SIZE) {
        printf("Log buffer is full, unable to log more input.\n");
        return;
    }
    if (log_length > 0) {
        log_buffer[log_length++] = '\n'; // Newline separator
    }
    strcpy(log_buffer + log_length, sanitized_input);
    log_length += length;
}

void display_log() {
    if (log_length == 0) {
        printf("No entries in the log.\n");
        return;
    }
    printf("Current Log:\n%s\n", log_buffer);
}