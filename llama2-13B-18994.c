//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_LEN 1024

// Structure to hold the error message and the line number
typedef struct {
    char *message;
    int line;
} Error;

// Function to print the error message and the line number
void print_error(Error err) {
    printf("Error on line %d: %s\n", err.line, err.message);
}

// Function to handle the error and print the message
void handle_error(const char *func, const char *file, int line, const char *message) {
    Error err = {message, line};
    print_error(err);
    if (func != NULL) {
        printf("Error in function %s\n", func);
    }
    if (file != NULL) {
        printf("Error in file %s\n", file);
    }
    exit(EXIT_FAILURE);
}

// Function to check if the input is valid
int check_input(const char *input) {
    if (strlen(input) > MAX_LEN) {
        handle_error("check_input", __FILE__, __LINE__, "Input too long");
        return 0;
    }
    return 1;
}

int main() {
    char input[MAX_LEN];
    printf("Enter a string: ");
    if (!fgets(input, MAX_LEN, stdin)) {
        handle_error("fgets", __FILE__, __LINE__, "Error reading input");
        return 0;
    }
    if (!check_input(input)) {
        handle_error("check_input", __FILE__, __LINE__, "Invalid input");
        return 0;
    }
    printf("Input: %s\n", input);
    return 0;
}