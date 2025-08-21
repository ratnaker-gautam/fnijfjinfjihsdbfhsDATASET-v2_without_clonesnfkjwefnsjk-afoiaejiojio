//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Function to clear the input buffer
void clearBuffer() {
    char c;
    do {
        c = getchar();
    } while (c!= '\n' && c!= EOF);
}

// Function to evaluate the expression
double evaluateExpression(char *expression) {
    double result = 0;
    char *token = strtok(expression, " ");
    while (token!= NULL) {
        if (isdigit(token[0])) {
            result += atof(token);
        } else if (strcmp(token, "+") == 0) {
            result += atof(strtok(NULL, " "));
        } else if (strcmp(token, "-") == 0) {
            result -= atof(strtok(NULL, " "));
        } else if (strcmp(token, "*") == 0) {
            result *= atof(strtok(NULL, " "));
        } else if (strcmp(token, "/") == 0) {
            result /= atof(strtok(NULL, " "));
        }
        token = strtok(NULL, " ");
    }
    return result;
}

// Function to print the result
void printResult(double result) {
    printf("Result: %.2f\n", result);
}

int main() {
    char input[100];
    while (1) {
        printf("Enter an expression: ");
        fgets(input, 100, stdin);
        clearBuffer();
        double result = evaluateExpression(input);
        printResult(result);
    }
    return 0;
}