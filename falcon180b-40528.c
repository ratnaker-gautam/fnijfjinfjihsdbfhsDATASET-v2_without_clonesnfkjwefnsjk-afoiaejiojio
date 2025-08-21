//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_NUMBERS 100

int main() {
    int num_operations;
    int num_numbers;
    double numbers[MAX_NUMBERS];
    char operation;

    printf("Enter the number of operations: ");
    scanf("%d", &num_operations);
    printf("Enter the number of numbers: ");
    scanf("%d", &num_numbers);

    for (int i = 0; i < num_numbers; i++) {
        printf("Enter number %d: ", i + 1);
        scanf("%lf", &numbers[i]);
    }

    for (int i = 0; i < num_operations; i++) {
        printf("Enter operation %d: ", i + 1);
        scanf(" %c", &operation);

        switch (operation) {
            case '+':
                printf("Result: %.2lf\n", numbers[0] + numbers[1]);
                break;
            case '-':
                printf("Result: %.2lf\n", numbers[0] - numbers[1]);
                break;
            case '*':
                printf("Result: %.2lf\n", numbers[0] * numbers[1]);
                break;
            case '/':
                if (numbers[1] == 0) {
                    printf("Error: Division by zero\n");
                } else {
                    printf("Result: %.2lf\n", numbers[0] / numbers[1]);
                }
                break;
            case '^':
                printf("Result: %.2lf\n", pow(numbers[0], numbers[1]));
                break;
            case's':
                printf("Result: %.2lf\n", sin(numbers[0]));
                break;
            case 'c':
                printf("Result: %.2lf\n", cos(numbers[0]));
                break;
            case 't':
                printf("Result: %.2lf\n", tan(numbers[0]));
                break;
            default:
                printf("Error: Invalid operation\n");
        }
    }

    return 0;
}