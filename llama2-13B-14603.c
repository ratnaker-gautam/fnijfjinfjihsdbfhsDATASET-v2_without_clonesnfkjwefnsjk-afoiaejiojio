//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMBER 1000
#define MAX_OPERATIONS 10

typedef struct {
    char operation[10];
    double number1, number2;
} math_operation;

int main() {
    srand(time(NULL));

    math_operation operations[MAX_OPERATIONS];
    int i, j, k;

    for (i = 0; i < MAX_OPERATIONS; i++) {
        operations[i].operation[0] = '+';
        operations[i].number1 = (double)rand() / RAND_MAX;
        operations[i].number2 = (double)rand() / RAND_MAX;
    }

    for (i = 0; i < MAX_OPERATIONS; i++) {
        for (j = i + 1; j < MAX_OPERATIONS; j++) {
            if (operations[i].number1 == operations[j].number1 || operations[i].number2 == operations[j].number2) {
                continue;
            }

            for (k = 0; k < 10; k++) {
                if (operations[i].operation[k] == operations[j].operation[k]) {
                    continue;
                }

                switch (operations[i].operation[k]) {
                    case '+':
                        operations[i].number1 += operations[j].number2;
                        operations[j].number2 = 0;
                        break;
                    case '-':
                        operations[i].number1 -= operations[j].number2;
                        operations[j].number2 = 0;
                        break;
                    case '*':
                        operations[i].number1 *= operations[j].number2;
                        operations[j].number2 = 0;
                        break;
                    case '/':
                        if (operations[j].number2 == 0) {
                            printf("Error: division by zero\n");
                            break;
                        }
                        operations[i].number1 /= operations[j].number2;
                        operations[j].number2 = 0;
                        break;
                    default:
                        break;
                }

                if (operations[i].number1 > MAX_NUMBER || operations[i].number2 > MAX_NUMBER) {
                    printf("Error: number out of range\n");
                    break;
                }
            }
        }
    }

    for (i = 0; i < MAX_OPERATIONS; i++) {
        printf("%c %f %f\n", operations[i].operation, operations[i].number1, operations[i].number2);
    }

    return 0;
}