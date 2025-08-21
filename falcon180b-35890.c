//Falcon-180B DATASET v1.0 Category: Error handling ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

int main() {
    // Initialize variables
    char* input_string = NULL;
    size_t input_size = 0;
    char* token = NULL;
    char* delimiter = " ";
    int count = 0;

    // Allocate memory for input string
    input_string = (char*) malloc(100 * sizeof(char));
    if (input_string == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for input string.\n");
        return 1;
    }

    // Read input string from user
    printf("Enter a string: ");
    if (fgets(input_string, 100, stdin) == NULL) {
        fprintf(stderr, "Error: Unable to read input string.\n");
        free(input_string);
        return 1;
    }

    // Remove newline character from input string
    input_size = strlen(input_string);
    if (input_size > 0 && input_string[input_size - 1] == '\n') {
        input_string[input_size - 1] = '\0';
        input_size--;
    }

    // Count number of tokens in input string
    token = strtok(input_string, delimiter);
    while (token!= NULL) {
        count++;
        token = strtok(NULL, delimiter);
    }

    // Print number of tokens in input string
    printf("Number of tokens: %d\n", count);

    // Free memory
    free(input_string);

    return 0;
}