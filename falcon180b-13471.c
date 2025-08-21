//Falcon-180B DATASET v1.0 Category: Error handling ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1000

int main() {
    char input[MAX_LINE_LENGTH];
    char *token;
    int num_tokens;
    char *delimiters = " \t\r\n\a";

    // Prompt user for input
    printf("Enter a string: ");

    // Read input string
    if (fgets(input, MAX_LINE_LENGTH, stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        exit(1);
    }

    // Remove newline character from input string
    if (input[strcspn(input, "\n")]!= '\0') {
        fprintf(stderr, "Input string too long\n");
        exit(1);
    }

    // Count number of tokens in input string
    num_tokens = 0;
    token = strtok(input, delimiters);
    while (token!= NULL) {
        num_tokens++;
        token = strtok(NULL, delimiters);
    }

    // Check for empty input string
    if (num_tokens == 0) {
        fprintf(stderr, "Empty input string\n");
        exit(1);
    }

    // Check for too many tokens
    if (num_tokens > 100) {
        fprintf(stderr, "Too many tokens\n");
        exit(1);
    }

    // Print number of tokens
    printf("Number of tokens: %d\n", num_tokens);

    return 0;
}