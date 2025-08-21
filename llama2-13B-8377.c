//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MIN_VALUE -1000000000
#define MAX_VALUE 1000000000

typedef struct {
    int num1;
    int num2;
    int sum;
    int product;
} equation;

equation equations[5];
int current_equation = 0;

void init_equations(void) {
    equations[0].num1 = 2;
    equations[0].num2 = 3;
    equations[0].sum = 5;
    equations[0].product = 6;

    equations[1].num1 = 4;
    equations[1].num2 = 5;
    equations[1].sum = 9;
    equations[1].product = 24;

    equations[2].num1 = 1;
    equations[2].num2 = 2;
    equations[2].sum = 3;
    equations[2].product = 4;

    equations[3].num1 = 3;
    equations[3].num2 = 4;
    equations[3].sum = 7;
    equations[3].product = 24;

    equations[4].num1 = 2;
    equations[4].num2 = 6;
    equations[4].sum = 8;
    equations[4].product = 12;
}

void solve_equations(void) {
    int i;
    for (i = 0; i < 5; i++) {
        if (equations[i].sum == 0) {
            printf("Equation %d: %d + %d = 0\n", i + 1, equations[i].num1, equations[i].num2);
        } else {
            printf("Equation %d: %d + %d = %d\n", i + 1, equations[i].num1, equations[i].num2, equations[i].sum);
        }
    }
}

int main(void) {
    srand(time(NULL));
    init_equations();
    solve_equations();
    return 0;
}