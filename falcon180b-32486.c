//Falcon-180B DATASET v1.0 Category: Error handling ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SIZE 100

int main() {
    int i, j, k;
    char str[SIZE];
    char *token;
    double num;
    int count = 0;

    // Prompt user for input
    printf("Enter a string: ");
    fgets(str, SIZE, stdin);

    // Remove newline character from input
    str[strcspn(str, "\n")] = '\0';

    // Tokenize input string
    token = strtok(str, " ");
    while (token!= NULL) {
        count++;

        // Check if token is a number
        if (isdigit(token[0])) {
            num = atof(token);

            // Check if number is within valid range
            if (num < 0 || num > 100) {
                printf("Error: Invalid number %s\n", token);
                exit(1);
            }

            // Check if number is an integer
            if (fabs(num - round(num)) > 0.0001) {
                printf("Error: Non-integer number %s\n", token);
                exit(1);
            }
        } else {
            printf("Error: Non-numeric token %s\n", token);
            exit(1);
        }

        token = strtok(NULL, " ");
    }

    // Check if there are any tokens left
    if (count == 0) {
        printf("Error: Empty input\n");
        exit(1);
    }

    // Print valid tokens
    for (i = 0; i < count; i++) {
        printf("%s ", strtok(str, " "));
    }

    return 0;
}