//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_INPUT 100
#define MAX_NUMBER 100000

int main() {
    int num[MAX_INPUT], i, j, k;
    char str[MAX_INPUT];
    char op[3];
    double result;

    // Initialize array with random numbers
    for (i = 0; i < MAX_INPUT; i++) {
        num[i] = (int)rand() % MAX_NUMBER;
    }

    // Read and validate user input
    printf("Enter a math expression (e.g. 2+2): ");
    fgets(str, MAX_INPUT, stdin);
    for (i = 0; i < MAX_INPUT; i++) {
        if (str[i] == ' ') {
            break;
        }
        if (str[i] < '0' || str[i] > '9') {
            printf("Invalid input. Please enter a number or arithmetic operator.\n");
            return 1;
        }
    }

    // Tokenize the input
    j = 0;
    for (i = 0; i < MAX_INPUT; i++) {
        if (str[i] == ' ' || str[i] == '\n') {
            op[j] = '\0';
            j++;
            if (j == 3) {
                break;
            }
        } else {
            op[j] = str[i];
        }
    }

    // Perform the arithmetic operation
    if (strcmp(op, "+") == 0) {
        result = num[0] + num[1];
    } else if (strcmp(op, "-") == 0) {
        result = num[0] - num[1];
    } else if (strcmp(op, "*") == 0) {
        result = num[0] * num[1];
    } else if (strcmp(op, "/") == 0) {
        result = num[0] / num[1];
    } else {
        printf("Invalid input. Please enter a valid arithmetic operator.\n");
        return 1;
    }

    // Print the result
    printf("Result: %f\n", result);

    // Free memory
    for (i = 0; i < MAX_INPUT; i++) {
        free(num[i]);
    }

    return 0;
}