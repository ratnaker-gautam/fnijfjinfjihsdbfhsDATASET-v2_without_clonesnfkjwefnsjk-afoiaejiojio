//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_INPUT_SIZE 1000

// Function prototypes
void sanitize_input(char* input);
bool is_valid_input(char* input);

int main() {
    char input[MAX_INPUT_SIZE];

    // Prompt user for input
    printf("Enter some text: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Sanitize input
    sanitize_input(input);

    // Check if input is valid
    if (is_valid_input(input)) {
        printf("Input is valid! ");
    } else {
        printf("Input is not valid. ");
    }

    return 0;
}

// Sanitizes user input by removing any non-alphanumeric characters and converting to lowercase
void sanitize_input(char* input) {
    int i, j;
    for (i = 0, j = 0; input[i]!= '\0'; i++) {
        if (isalnum(input[i])) {
            input[j++] = tolower(input[i]);
        }
    }
    input[j] = '\0';
}

// Checks if user input is valid (contains only alphanumeric characters)
bool is_valid_input(char* input) {
    int i;
    for (i = 0; input[i]!= '\0'; i++) {
        if (!isalnum(input[i])) {
            return false;
        }
    }
    return true;
}