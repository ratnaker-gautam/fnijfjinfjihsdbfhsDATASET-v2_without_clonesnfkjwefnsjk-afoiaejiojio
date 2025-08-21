//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct calculator {
    char buffer[MAX_BUFFER_SIZE];
    int top;
    int history[MAX_BUFFER_SIZE];
    int history_top;
} calculator;

calculator* calculator_init() {
    calculator* c = malloc(sizeof(calculator));
    c->top = 0;
    c->history_top = 0;
    return c;
}

void calculator_push(calculator* c, char num) {
    c->buffer[c->top++] = num;
}

void calculator_pop(calculator* c) {
    c->top--;
}

void calculator_history_push(calculator* c, char num) {
    c->history[c->history_top++] = num;
}

void calculator_clear(calculator* c) {
    c->top = 0;
    c->history_top = 0;
}

void calculator_print(calculator* c) {
    for (int i = 0; i < c->top; i++) {
        printf("%c ", c->buffer[i]);
    }
    printf("\n");
}

int main() {
    calculator* c = calculator_init();

    // Example usage
    calculator_push(c, '5');
    calculator_push(c, '3');
    calculator_push(c, '+');
    calculator_push(c, '2');
    calculator_push(c, '*');
    calculator_push(c, '4');
    calculator_push(c, '=');

    calculator_print(c);

    // History
    printf("History:\n");
    for (int i = 0; i < c->history_top; i++) {
        printf("%c ", c->history[i]);
    }

    printf("\n");

    calculator_clear(c);
    calculator_print(c);

    free(c);

    return 0;
}