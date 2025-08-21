//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int is_valid_input(char *input) {
    int i = 0;
    while (input[i]) {
        if (!isalnum(input[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

int is_numeric(char *input) {
    int i = 0;
    while (input[i]) {
        if (!isdigit(input[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

int is_alpha(char *input) {
    int i = 0;
    while (input[i]) {
        if (!isalpha(input[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // remove newline character from input

    if (is_valid_input(input)) {
        printf("Valid input.\n");
    } else {
        printf("Invalid input.\n");
    }

    if (is_numeric(input)) {
        printf("Input is numeric.\n");
    } else {
        printf("Input is not numeric.\n");
    }

    if (is_alpha(input)) {
        printf("Input is alphabetic.\n");
    } else {
        printf("Input is not alphabetic.\n");
    }

    return 0;
}