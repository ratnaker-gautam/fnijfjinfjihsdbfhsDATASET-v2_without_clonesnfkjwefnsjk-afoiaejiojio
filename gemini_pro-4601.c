//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <regex.h>

// Define the regular expression patterns
#define PHONE_PATTERN "^\\(?\\d{3}\\)?[-.\\s]\\d{3}[-.\\s]\\d{4}$"
#define EMAIL_PATTERN "^[a-zA-Z0-9_.+-]+@[a-zA-Z0-9-]+\.[a-zA-Z0-9-.]+$"
#define URL_PATTERN "^(https?://)?(www\\.)?[-a-zA-Z0-9@:%._\\+~#=]{1,256}\\.[a-zA-Z0-9()]{1,6}\\b([-a-zA-Z0-9()@:%_\\+.~#?&/=]*)$"

// Define the input types
typedef enum {
    PHONE_TYPE,
    EMAIL_TYPE,
    URL_TYPE
} input_type;

// Define the sanitizer function
bool sanitize_input(const char *input, input_type type) {
    // Compile the regular expression
    regex_t regex;
    int regex_compile_status = regcomp(&regex, type == PHONE_TYPE ? PHONE_PATTERN : (type == EMAIL_TYPE ? EMAIL_PATTERN : URL_PATTERN), REG_EXTENDED);
    if (regex_compile_status != 0) {
        fprintf(stderr, "Error compiling regular expression: %s", strerror(regex_compile_status));
        return false;
    }

    // Match the input against the regular expression
    regmatch_t match;
    int regex_match_status = regexec(&regex, input, 1, &match, 0);
    regfree(&regex);

    // Return whether the input matches the regular expression
    return regex_match_status == 0;
}

// Get user input
char *get_user_input(input_type type) {
    // Allocate memory for the input
    char *input = malloc(1024);
    if (input == NULL) {
        fprintf(stderr, "Error allocating memory for user input");
        return NULL;
    }

    // Prompt the user for input
    printf("Enter a %s: ", type == PHONE_TYPE ? "phone number" : (type == EMAIL_TYPE ? "email address" : "URL"));

    // Read the input from the user
    fgets(input, 1024, stdin);

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = '\0';

    // Return the input
    return input;
}

// Print the sanitized input
void print_sanitized_input(const char *input, input_type type) {
    // Check if the input is valid
    if (!sanitize_input(input, type)) {
        printf("Invalid %s: %s\n", type == PHONE_TYPE ? "phone number" : (type == EMAIL_TYPE ? "email address" : "URL"), input);
        return;
    }

    // Print the sanitized input
    printf("Sanitized %s: %s\n", type == PHONE_TYPE ? "phone number" : (type == EMAIL_TYPE ? "email address" : "URL"), input);
}

// Main function
int main() {
    // Get the user's input
    char *phone_number = get_user_input(PHONE_TYPE);
    char *email_address = get_user_input(EMAIL_TYPE);
    char *url = get_user_input(URL_TYPE);

    // Print the sanitized input
    print_sanitized_input(phone_number, PHONE_TYPE);
    print_sanitized_input(email_address, EMAIL_TYPE);
    print_sanitized_input(url, URL_TYPE);

    // Free the allocated memory
    free(phone_number);
    free(email_address);
    free(url);

    return 0;
}