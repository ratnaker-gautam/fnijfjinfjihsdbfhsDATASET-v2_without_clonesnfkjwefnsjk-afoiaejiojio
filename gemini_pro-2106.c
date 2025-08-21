//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_STACK_SIZE 100

typedef struct {
    double data[MAX_STACK_SIZE];
    int top;
} stack;

void stack_init(stack *s) {
    s->top = -1;
}

int stack_push(stack *s, double val) {
    if (s->top == MAX_STACK_SIZE - 1) {
        return -1;
    }
    s->data[++s->top] = val;
    return 0;
}

double stack_pop(stack *s) {
    if (s->top == -1) {
        return NAN;
    }
    return s->data[s->top--];
}

double stack_peek(stack *s) {
    if (s->top == -1) {
        return NAN;
    }
    return s->data[s->top];
}

int main() {
    stack s;
    stack_init(&s);
    char input[100];

    while (1) {
        printf("> ");
        scanf("%s", input);

        if (strcmp(input, "exit") == 0) {
            break;
        } else if (strcmp(input, "+") == 0) {
            double a = stack_pop(&s);
            double b = stack_pop(&s);
            stack_push(&s, a + b);
        } else if (strcmp(input, "-") == 0) {
            double a = stack_pop(&s);
            double b = stack_pop(&s);
            stack_push(&s, b - a);
        } else if (strcmp(input, "*") == 0) {
            double a = stack_pop(&s);
            double b = stack_pop(&s);
            stack_push(&s, a * b);
        } else if (strcmp(input, "/") == 0) {
            double a = stack_pop(&s);
            double b = stack_pop(&s);
            stack_push(&s, b / a);
        } else if (strcmp(input, "pow") == 0) {
            double a = stack_pop(&s);
            double b = stack_pop(&s);
            stack_push(&s, pow(b, a));
        } else if (strcmp(input, "sqrt") == 0) {
            double a = stack_pop(&s);
            stack_push(&s, sqrt(a));
        } else if (strcmp(input, "sin") == 0) {
            double a = stack_pop(&s);
            stack_push(&s, sin(a));
        } else if (strcmp(input, "cos") == 0) {
            double a = stack_pop(&s);
            stack_push(&s, cos(a));
        } else if (strcmp(input, "tan") == 0) {
            double a = stack_pop(&s);
            stack_push(&s, tan(a));
        } else if (strcmp(input, "log") == 0) {
            double a = stack_pop(&s);
            stack_push(&s, log(a));
        } else if (strcmp(input, "exp") == 0) {
            double a = stack_pop(&s);
            stack_push(&s, exp(a));
        } else {
            double val = atof(input);
            stack_push(&s, val);
        }

        printf("%f\n", stack_peek(&s));
    }

    return 0;
}