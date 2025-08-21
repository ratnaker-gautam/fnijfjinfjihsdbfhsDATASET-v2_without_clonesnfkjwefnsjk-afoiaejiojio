//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct calculator {
    int precision;
    double value;
} calculator;

void initialize_calculator(calculator* c) {
    c->precision = 6;
    c->value = 0.0;
}

void add_to_calculator(calculator* c, double value) {
    c->value += value;
}

void subtract_from_calculator(calculator* c, double value) {
    c->value -= value;
}

void multiply_by_calculator(calculator* c, double value) {
    c->value *= value;
}

void divide_by_calculator(calculator* c, double value) {
    c->value /= value;
}

void square_root_calculator(calculator* c) {
    c->value = sqrt(c->value);
}

void clear_calculator(calculator* c) {
    c->value = 0.0;
}

void print_calculator(calculator* c) {
    printf("Precision: %d\n", c->precision);
    printf("Value: %.6f\n", c->value);
}

int main() {
    calculator calculator;
    initialize_calculator(&calculator);

    printf("Let's do some math!\n");

    add_to_calculator(&calculator, 10.5);
    subtract_from_calculator(&calculator, 5.2);
    multiply_by_calculator(&calculator, 2.7);
    divide_by_calculator(&calculator, 1.9);
    square_root_calculator(&calculator);

    print_calculator(&calculator);

    clear_calculator(&calculator);

    printf("That was fun! Let's try again.\n");

    add_to_calculator(&calculator, -12.3);
    subtract_from_calculator(&calculator, -7.8);
    multiply_by_calculator(&calculator, -3.5);
    divide_by_calculator(&calculator, -0.6);
    square_root_calculator(&calculator);

    print_calculator(&calculator);

    return 0;
}