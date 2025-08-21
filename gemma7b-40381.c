//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct calculator {
    char buffer[MAX_BUFFER_SIZE];
    int position;
    int history[10];
    int history_index;
} calculator;

calculator* calculator_init() {
    calculator* cal = malloc(sizeof(calculator));
    cal->position = 0;
    cal->history_index = 0;
    return cal;
}

void calculator_add(calculator* cal, int num) {
    char num_str[11];
    sprintf(num_str, "%d", num);
    calculator_append(cal, num_str);
    cal->history[cal->history_index++] = num;
}

void calculator_append(calculator* cal, char* str) {
    int i = 0;
    for (; str[i] != '\0'; i++) {
        if (cal->position >= MAX_BUFFER_SIZE - 1) {
            return;
        }
        cal->buffer[cal->position++] = str[i];
    }
}

void calculator_clear(calculator* cal) {
    cal->position = 0;
    cal->history_index = 0;
    memset(cal->buffer, 0, MAX_BUFFER_SIZE);
}

int main() {
    calculator* cal = calculator_init();

    // Perform calculations
    calculator_add(cal, 10);
    calculator_add(cal, 20);
    calculator_add(cal, 30);

    // Display history
    int i = 0;
    for (; i < cal->history_index; i++) {
        printf("%d ", cal->history[i]);
    }

    // Clear calculator
    calculator_clear(cal);

    // Perform more calculations
    calculator_add(cal, 40);
    calculator_add(cal, 50);

    // Display history after clearing
    for (; i < cal->history_index; i++) {
        printf("%d ", cal->history[i]);
    }

    return 0;
}