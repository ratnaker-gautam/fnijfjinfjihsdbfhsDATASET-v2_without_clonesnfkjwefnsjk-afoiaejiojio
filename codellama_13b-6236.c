//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: dynamic
/*
 * Scientific Calculator Implementation in C
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to store the calculator's state
typedef struct {
    double result;
    double operand1;
    double operand2;
    char operation;
} calculator_state_t;

// Define a function to perform the requested operation
void perform_operation(calculator_state_t *state) {
    switch (state->operation) {
        case '+':
            state->result = state->operand1 + state->operand2;
            break;
        case '-':
            state->result = state->operand1 - state->operand2;
            break;
        case '*':
            state->result = state->operand1 * state->operand2;
            break;
        case '/':
            state->result = state->operand1 / state->operand2;
            break;
        case '^':
            state->result = pow(state->operand1, state->operand2);
            break;
        default:
            state->result = NAN;
            break;
    }
}

// Define a function to clear the calculator's state
void clear_state(calculator_state_t *state) {
    state->result = 0.0;
    state->operand1 = 0.0;
    state->operand2 = 0.0;
    state->operation = 0;
}

// Define a function to print the calculator's state
void print_state(calculator_state_t *state) {
    printf("result: %f\noperand1: %f\noperand2: %f\noperation: %c\n", state->result, state->operand1, state->operand2, state->operation);
}

// Define a function to get user input
double get_input() {
    double input;
    scanf("%lf", &input);
    return input;
}

// Define a function to get user input for operation
char get_operation() {
    char operation;
    scanf("%c", &operation);
    return operation;
}

int main() {
    calculator_state_t state;
    clear_state(&state);

    while (1) {
        // Get user input
        double operand1 = get_input();
        char operation = get_operation();
        double operand2 = get_input();

        // Perform operation
        state.operand1 = operand1;
        state.operand2 = operand2;
        state.operation = operation;
        perform_operation(&state);

        // Print state
        print_state(&state);

        // Clear state for next calculation
        clear_state(&state);
    }

    return 0;
}