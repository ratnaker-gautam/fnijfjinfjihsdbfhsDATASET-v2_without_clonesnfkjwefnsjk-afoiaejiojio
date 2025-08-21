//Falcon2-11B DATASET v1.0 Category: User Input Sanitizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    char input[100];
    int i;

    // Get user input
    printf("Please enter a string: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    // Check if input is empty
    if (strlen(input) == 0) {
        printf("Input is empty\n");
        return 0;
    }

    // Check if input contains only letters
    for (i = 0; i < strlen(input); i++) {
        if (!isalpha(input[i])) {
            printf("Input contains non-letter characters\n");
            return 0;
        }
    }

    // Check if input contains only numbers
    for (i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            printf("Input contains non-digit characters\n");
            return 0;
        }
    }

    // Check if input contains only special characters
    for (i = 0; i < strlen(input); i++) {
        if (!isspace(input[i])) {
            printf("Input contains non-space characters\n");
            return 0;
        }
    }

    // Input is sanitized
    printf("Input is sanitized\n");

    return 0;
}