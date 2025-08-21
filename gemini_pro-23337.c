//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef enum {
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_POW,
    OP_SQRT,
    OP_SIN,
    OP_COS,
    OP_TAN,
    OP_LOG,
    OP_EXP
} op_t;

typedef struct {
    double num1;
    double num2;
    op_t op;
} calc_t;

int main() {
    calc_t calc;

    printf("Welcome to the Retro Scientific Calculator!\n");
    printf("-----------------------------------------\n");

    while (1) {
        printf("Enter a calculation (e.g. 2 + 3): ");
        scanf("%lf %c %lf", &calc.num1, &calc.op, &calc.num2);

        switch (calc.op) {
            case OP_ADD:
                printf("%.2lf + %.2lf = %.2lf\n", calc.num1, calc.num2, calc.num1 + calc.num2);
                break;
            case OP_SUB:
                printf("%.2lf - %.2lf = %.2lf\n", calc.num1, calc.num2, calc.num1 - calc.num2);
                break;
            case OP_MUL:
                printf("%.2lf * %.2lf = %.2lf\n", calc.num1, calc.num2, calc.num1 * calc.num2);
                break;
            case OP_DIV:
                if (calc.num2 == 0) {
                    printf("Error: Division by zero!\n");
                } else {
                    printf("%.2lf / %.2lf = %.2lf\n", calc.num1, calc.num2, calc.num1 / calc.num2);
                }
                break;
            case OP_POW:
                printf("%.2lf ^ %.2lf = %.2lf\n", calc.num1, calc.num2, pow(calc.num1, calc.num2));
                break;
            case OP_SQRT:
                if (calc.num1 < 0) {
                    printf("Error: Square root of a negative number!\n");
                } else {
                    printf("sqrt(%.2lf) = %.2lf\n", calc.num1, sqrt(calc.num1));
                }
                break;
            case OP_SIN:
                printf("sin(%.2lf) = %.2lf\n", calc.num1, sin(calc.num1));
                break;
            case OP_COS:
                printf("cos(%.2lf) = %.2lf\n", calc.num1, cos(calc.num1));
                break;
            case OP_TAN:
                if (cos(calc.num1) == 0) {
                    printf("Error: Tangent of 90 degrees!\n");
                } else {
                    printf("tan(%.2lf) = %.2lf\n", calc.num1, tan(calc.num1));
                }
                break;
            case OP_LOG:
                if (calc.num1 <= 0) {
                    printf("Error: Logarithm of a non-positive number!\n");
                } else {
                    printf("log(%.2lf) = %.2lf\n", calc.num1, log(calc.num1));
                }
                break;
            case OP_EXP:
                printf("exp(%.2lf) = %.2lf\n", calc.num1, exp(calc.num1));
                break;
            default:
                printf("Error: Invalid operator!\n");
                break;
        }

        printf("\nPress 'q' to quit or any other key to continue: ");
        if (getchar() == 'q') {
            break;
        }
    }

    printf("\nThank you for using the Retro Scientific Calculator!");

    return 0;
}