//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

typedef struct {
    char input[MAX_SIZE];
    int index;
} InputBuffer;

void initBuffer(InputBuffer *buffer) {
    buffer->index = 0;
    buffer->input[0] = '\0';
}

void appendChar(InputBuffer *buffer, char c) {
    if (buffer->index >= MAX_SIZE - 1) {
        printf("Input buffer overflow\n");
        exit(1);
    }
    buffer->input[buffer->index++] = c;
    buffer->input[buffer->index] = '\0';
}

void backspace(InputBuffer *buffer) {
    if (buffer->index == 0) {
        printf("Input buffer underflow\n");
        exit(1);
    }
    buffer->index--;
    buffer->input[buffer->index] = '\0';
}

double evaluateExpression(char *expr) {
    double result = 0;
    int i = 0;
    while (expr[i]!= '\0') {
        if (expr[i] == '+') {
            result += evaluateExpression(expr + i + 1);
        } else if (expr[i] == '-') {
            result -= evaluateExpression(expr + i + 1);
        } else if (expr[i] == '*') {
            result *= evaluateExpression(expr + i + 1);
        } else if (expr[i] == '/') {
            result /= evaluateExpression(expr + i + 1);
        } else if (expr[i] >= '0' && expr[i] <= '9') {
            result = 10 * result + expr[i] - '0';
        } else if (expr[i] == '(') {
            i++;
            while (expr[i]!= ')') {
                i++;
            }
            i++;
        } else {
            printf("Invalid input\n");
            exit(1);
        }
        i++;
    }
    return result;
}

int main() {
    InputBuffer input;
    initBuffer(&input);
    printf("Enter an expression: ");
    fgets(input.input, MAX_SIZE, stdin);
    double result = evaluateExpression(input.input);
    printf("Result: %lf\n", result);
    return 0;
}