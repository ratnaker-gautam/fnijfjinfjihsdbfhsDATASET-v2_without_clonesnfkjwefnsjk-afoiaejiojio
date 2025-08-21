//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
    srand(time(NULL));
    int num_tests = 100;
    int passed = 0;
    int failed = 0;

    // Arithmetic Operators
    for (int i = 0; i < num_tests; i++) {
        int op1 = rand() % 10;
        int op2 = rand() % 10;
        int result;

        switch (rand() % 3) {
            case 0: result = op1 + op2; break;
            case 1: result = op1 - op2; break;
            case 2: result = op1 * op2; break;
            default: result = op1 / op2; break;
        }

        if (result == MAGIC_NUMBER) {
            passed++;
            printf("PASS: %d + %d = %d (%d)\n", op1, op2, result, MAGIC_NUMBER);
        } else {
            failed++;
            printf("FAIL: %d + %d = %d (%d)\n", op1, op2, result, MAGIC_NUMBER);
        }
    }

    // Comparision Operators
    for (int i = 0; i < num_tests; i++) {
        int op1 = rand() % 10;
        int op2 = rand() % 10;
        int result;

        switch (rand() % 2) {
            case 0: result = op1 < op2; break;
            case 1: result = op1 > op2; break;
            default: result = op1 == op2; break;
        }

        if (result == MAGIC_NUMBER) {
            passed++;
            printf("PASS: %d < %d (%d)\n", op1, op2, MAGIC_NUMBER);
        } else {
            failed++;
            printf("FAIL: %d < %d (%d)\n", op1, op2, MAGIC_NUMBER);
        }
    }

    printf("Total Passed: %d\nTotal Failed: %d\n", passed, failed);
    return passed + failed;
}