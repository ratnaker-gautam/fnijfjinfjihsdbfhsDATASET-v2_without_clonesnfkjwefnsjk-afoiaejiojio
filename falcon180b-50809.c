//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LENGTH 100

char input[MAX_LENGTH];

void clearInput() {
    memset(input, 0, MAX_LENGTH);
}

void appendChar(char c) {
    int i = strlen(input);
    if (i >= MAX_LENGTH - 1) {
        printf("Input too long\n");
        return;
    }
    input[i] = c;
    input[i + 1] = '\0';
}

int isValidInput() {
    int i = 0;
    while (input[i]!= '\0') {
        if (!isdigit(input[i]) && input[i]!= '.') {
            return 0;
        }
        i++;
    }
    return 1;
}

double evaluateInput() {
    double result = 0;
    int i = 0;
    while (input[i]!= '\0') {
        if (input[i] == '.') {
            result += pow(10, strlen(input) - i - 1);
        } else {
            result = result * 10 + input[i] - '0';
        }
        i++;
    }
    return result;
}

int main() {
    printf("Scientific Calculator\n");
    while (1) {
        clearInput();
        printf("Enter expression: ");
        fgets(input, MAX_LENGTH, stdin);
        int validInput = isValidInput();
        if (!validInput) {
            clearInput();
            continue;
        }
        double result = evaluateInput();
        printf("Result: %lf\n", result);
    }
    return 0;
}