//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Elementary, my dear Watson!
typedef enum {
    ADD,
    SUBTRACT,
    MULTIPLY,
    DIVIDE,
    POWER,
    LOGARITHM,
    SIN,
    COS,
    TAN,
    ARCSIN,
    ARCCOS,
    ARCTAN
} Operation;

// The game is afoot!
typedef struct {
    double operand1;
    double operand2;
    Operation operation;
} Calculation;

// The devil's in the details.
void calculate(Calculation *calculation) {
    double result;
    switch (calculation->operation) {
        case ADD:
            result = calculation->operand1 + calculation->operand2;
            break;
        case SUBTRACT:
            result = calculation->operand1 - calculation->operand2;
            break;
        case MULTIPLY:
            result = calculation->operand1 * calculation->operand2;
            break;
        case DIVIDE:
            result = calculation->operand1 / calculation->operand2;
            break;
        case POWER:
            result = pow(calculation->operand1, calculation->operand2);
            break;
        case LOGARITHM:
            result = log(calculation->operand2) / log(calculation->operand1);
            break;
        case SIN:
            result = sin(calculation->operand1);
            break;
        case COS:
            result = cos(calculation->operand1);
            break;
        case TAN:
            result = tan(calculation->operand1);
            break;
        case ARCSIN:
            result = asin(calculation->operand1);
            break;
        case ARCCOS:
            result = acos(calculation->operand1);
            break;
        case ARCTAN:
            result = atan(calculation->operand1);
            break;
    }
    printf("The result, my dear Watson, is %f.\n", result);
}

// The world is full of obvious things which nobody by any chance ever observes.
int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s operand1 operation operand2\n", argv[0]);
        return 1;
    }

    Calculation calculation;
    calculation.operand1 = atof(argv[1]);
    calculation.operand2 = atof(argv[3]);

    if (strcmp(argv[2], "+") == 0) {
        calculation.operation = ADD;
    } else if (strcmp(argv[2], "-") == 0) {
        calculation.operation = SUBTRACT;
    } else if (strcmp(argv[2], "*") == 0) {
        calculation.operation = MULTIPLY;
    } else if (strcmp(argv[2], "/") == 0) {
        calculation.operation = DIVIDE;
    } else if (strcmp(argv[2], "^") == 0) {
        calculation.operation = POWER;
    } else if (strcmp(argv[2], "log") == 0) {
        calculation.operation = LOGARITHM;
    } else if (strcmp(argv[2], "sin") == 0) {
        calculation.operation = SIN;
    } else if (strcmp(argv[2], "cos") == 0) {
        calculation.operation = COS;
    } else if (strcmp(argv[2], "tan") == 0) {
        calculation.operation = TAN;
    } else if (strcmp(argv[2], "asin") == 0) {
        calculation.operation = ARCSIN;
    } else if (strcmp(argv[2], "acos") == 0) {
        calculation.operation = ARCCOS;
    } else if (strcmp(argv[2], "atan") == 0) {
        calculation.operation = ARCTAN;
    } else {
        fprintf(stderr, "Invalid operation: %s\n", argv[2]);
        return 1;
    }

    calculate(&calculation);

    return 0;
}