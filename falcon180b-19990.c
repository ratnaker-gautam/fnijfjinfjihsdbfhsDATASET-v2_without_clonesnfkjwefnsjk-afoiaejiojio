//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT 100
#define MAX_NUM_ERRORS 10

// Function to sanitize input
void sanitize_input(char *input) {
    int i, j;
    for (i = 0, j = 0; i < strlen(input) && j < MAX_INPUT - 1; i++) {
        if (isdigit(input[i])) {
            input[j++] = input[i];
        }
    }
    input[j] = '\0';
}

// Function to check if input is a valid number
int is_valid_number(char *input) {
    int i, j;
    for (i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char input[MAX_INPUT];
    int num_errors = 0;

    printf("Enter a number: ");
    fgets(input, MAX_INPUT, stdin);
    sanitize_input(input);

    while (!is_valid_number(input) && num_errors < MAX_NUM_ERRORS) {
        printf("Invalid input. Please enter a valid number: ");
        fgets(input, MAX_INPUT, stdin);
        sanitize_input(input);
        num_errors++;
    }

    if (num_errors >= MAX_NUM_ERRORS) {
        printf("Too many errors. Exiting program.\n");
        return 1;
    }

    printf("You entered: %s\n", input);
    return 0;
}