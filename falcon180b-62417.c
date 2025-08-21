//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT_SIZE 100

typedef struct {
    char input[MAX_INPUT_SIZE];
    int pos;
} Calculator;

void init(Calculator* calc) {
    calc->pos = 0;
    calc->input[0] = '\0';
}

void clear(Calculator* calc) {
    init(calc);
    printf("Calculator cleared.\n");
}

void append(Calculator* calc, char c) {
    if (calc->pos >= MAX_INPUT_SIZE - 1) {
        printf("Error: Input too long.\n");
        return;
    }
    calc->input[calc->pos++] = c;
    calc->input[calc->pos] = '\0';
}

double evaluate(Calculator* calc) {
    char* endptr;
    double result = strtod(calc->input, &endptr);
    if (endptr!= calc->input + strlen(calc->input)) {
        printf("Error: Invalid input.\n");
        return 0;
    }
    init(calc);
    return result;
}

int main() {
    Calculator calc;
    init(&calc);

    while (1) {
        printf(">>> ");
        char c;
        while ((c = getchar())!= '\n') {
            if (c == '\b' && calc.pos > 0) {
                calc.pos--;
                printf("\b \b");
            } else if (c >= '0' && c <= '9') {
                append(&calc, c);
            } else if (c == '.') {
                if (calc.pos == 0 || calc.input[calc.pos - 1] == '.') {
                    printf("Error: Invalid input.\n");
                    init(&calc);
                } else {
                    append(&calc, '.');
                }
            } else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
                append(&calc, c);
            } else if (c == '=') {
                double result = evaluate(&calc);
                if (result!= 0) {
                    printf("Result: %lf\n", result);
                }
            }
        }
    }

    return 0;
}