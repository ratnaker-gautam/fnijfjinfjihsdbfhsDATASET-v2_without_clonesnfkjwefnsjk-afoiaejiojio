//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LEN 100
#define MAX_ERROR_LEN 100

// Define some error messages
#define ERR_INVALID_INPUT "Invalid input detected! Please try again."
#define ERR_UNEXPECTED_END "Unexpected end of input encountered."

// Function to get input from user
void get_input(char *buffer, int max_len) {
    printf("Please enter a message (max %d characters): ", max_len);
    fgets(buffer, max_len, stdin);
    buffer[max_len - 1] = '\0'; // Truncate input to max_len - 1
}

// Function to print error message and exit
void print_error_and_exit(const char *error_message) {
    printf("%s\n", error_message);
    exit(EXIT_FAILURE);
}

int main() {
    char message[MAX_INPUT_LEN];
    int len;

    // Get input from user
    get_input(message, MAX_INPUT_LEN);

    // Check if input is empty
    if (message[0] == '\0') {
        print_error_and_exit(ERR_INVALID_INPUT);
    }

    // Check if input is too long
    len = strlen(message);
    if (len > MAX_INPUT_LEN) {
        print_error_and_exit(ERR_INVALID_INPUT);
    }

    // Check if input contains invalid characters
    if (strpbrk(message, "!@#$%^&*()_+\-") != NULL) {
        print_error_and_exit(ERR_INVALID_INPUT);
    }

    // Print message
    printf("Your message is: %s\n", message);

    return 0;
}