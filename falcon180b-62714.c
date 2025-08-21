//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int num1, num2, result;
    char operator;
    time_t start, end;
    double elapsed;

    srand(time(NULL));
    num1 = rand() % 100;
    num2 = rand() % 100;
    operator = rand() % 4 + 1; // 1 for addition, 2 for subtraction, 3 for multiplication, 4 for division

    switch (operator) {
        case 1:
            printf("Performing addition...\n");
            result = num1 + num2;
            break;
        case 2:
            printf("Performing subtraction...\n");
            result = num1 - num2;
            break;
        case 3:
            printf("Performing multiplication...\n");
            result = num1 * num2;
            break;
        case 4:
            printf("Performing division...\n");
            if (num2 == 0) {
                printf("Error: Division by zero\n");
                return 1;
            }
            result = num1 / num2;
            break;
    }

    start = clock();
    for (int i = 0; i < 1000000; i++) {
        result += i;
    }
    end = clock();
    elapsed = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Result: %d\n", result);
    printf("Elapsed time: %.6f seconds\n", elapsed);

    return 0;
}